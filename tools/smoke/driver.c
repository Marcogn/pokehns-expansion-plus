// Runs a ROM in libmgba with no window, commanded from stdin by smoke.py.
// About 30 times faster than real time; see docs/claude/emulator.md.
//
//   run N            N frames with no key held
//   key MASK N       N frames holding the keys, then releases them
//   r ADDR LEN       prints LEN bytes in hex
//   w ADDR HEX       writes bytes
//   call ADDR A B C D  calls a Thumb function between two frames, prints r0
//   shot FILE        the screen as a binary PPM
//   clock SECONDS    sets the cartridge clock (Unix time, stands still)
//   reset            the reset button (the battery save is kept)
//   save FILE / load FILE   a savestate
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mgba/core/config.h>
#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <mgba/core/serialize.h>
#include <mgba/internal/arm/arm.h>
#include <mgba/internal/arm/isa-inlines.h>
#include <mgba-util/vfs.h>

#define CALL_STEP_LIMIT 200000000

static color_t sScreen[256 * 256];

static void Quiet(struct mLogger *log, int category, enum mLogLevel level, const char *fmt, va_list args)
{
    (void)log; (void)category; (void)level; (void)fmt; (void)args;
}

static bool Call(struct mCore *core, uint32_t function, const uint32_t *args, uint32_t *result)
{
    struct ARMCore *cpu = core->cpu;
    int32_t gprs[16];
    uint32_t steps = 0, back;
    union PSR cpsr;

    // Between two instructions of the main loop, not inside an interrupt.
    while (cpu->privilegeMode != MODE_SYSTEM || cpu->executionMode != MODE_THUMB)
    {
        if (++steps > CALL_STEP_LIMIT)
            return false;
        core->step(core);
    }
    memcpy(gprs, cpu->gprs, sizeof(gprs));
    cpsr = cpu->cpsr;
    back = gprs[ARM_PC] - WORD_SIZE_THUMB;
    memcpy(cpu->gprs, args, 4 * sizeof(*args));
    cpu->gprs[ARM_LR] = back | 1;
    cpu->gprs[ARM_PC] = function & ~1;
    ThumbWritePC(cpu);
    do
    {
        core->step(core);
        if (++steps > CALL_STEP_LIMIT)
            return false;
    } while ((uint32_t)cpu->gprs[ARM_PC] - WORD_SIZE_THUMB != back
          || cpu->privilegeMode != MODE_SYSTEM
          || cpu->gprs[ARM_SP] != gprs[ARM_SP]);
    *result = cpu->gprs[0];
    memcpy(cpu->gprs, gprs, sizeof(gprs));
    cpu->cpsr = cpsr;
    cpu->gprs[ARM_PC] = back;
    ThumbWritePC(cpu);
    return true;
}

int main(int argc, char **argv)
{
    static char line[1 << 16], text[1 << 15];
    static struct mLogger logger = { .log = Quiet };
    struct mCore *core;
    unsigned width, height;

    if (argc != 3)
        return fprintf(stderr, "usage: driver ROM SAVE\n"), 2;
    mLogSetDefaultLogger(&logger);
    core = mCoreFind(argv[1]);
    if (core == NULL || !core->init(core))
        return fprintf(stderr, "not a ROM: %s\n", argv[1]), 2;
    mCoreInitConfig(core, NULL);
    core->desiredVideoDimensions(core, &width, &height);
    core->setVideoBuffer(core, sScreen, 256);
    if (!mCoreLoadFile(core, argv[1]))
        return fprintf(stderr, "cannot load %s\n", argv[1]), 2;
    core->loadSave(core, VFileOpen(argv[2], O_CREAT | O_RDWR));
    // A clock that does not depend on the day the test runs: 2026-06-15 12:00.
    // "clock" moves it.
    core->rtc.override = RTC_FAKE_EPOCH;
    core->rtc.value = 1781524800000LL;
    core->reset(core);

    while (fgets(line, sizeof(line), stdin))
    {
        unsigned a, b, args[4] = {0}, i;
        long long seconds;

        if (sscanf(line, "run %u", &a) == 1)
        {
            while (a--)
                core->runFrame(core);
        }
        else if (sscanf(line, "key %u %u", &a, &b) == 2)
        {
            core->setKeys(core, a);
            while (b--)
                core->runFrame(core);
            core->setKeys(core, 0);
        }
        else if (sscanf(line, "r %x %u", &a, &b) == 2)
        {
            for (i = 0; i < b; i++)
                printf("%02x", core->busRead8(core, a + i));
        }
        else if (sscanf(line, "w %x %32767s", &a, text) == 2)
        {
            for (i = 0; sscanf(&text[i * 2], "%2x", &b) == 1; i++)
                core->busWrite8(core, a + i, b);
        }
        else if (sscanf(line, "call %x %x %x %x %x", &a, &args[0], &args[1], &args[2], &args[3]) >= 1)
        {
            uint32_t result;

            if (Call(core, a, args, &result))
                printf("%08x", result);
            else
                printf("stuck");
        }
        else if (sscanf(line, "shot %32767s", text) == 1)
        {
            FILE *file = fopen(text, "wb");

            fprintf(file, "P6 %u %u 255\n", width, height);
            for (i = 0; i < width * height; i++)
                fwrite(&sScreen[i / width * 256 + i % width], 1, 3, file);
            fclose(file);
        }
        else if (sscanf(line, "clock %lld", &seconds) == 1)
        {
            core->rtc.value = seconds * 1000;
        }
        else if (strncmp(line, "reset", 5) == 0)
        {
            core->reset(core);
        }
        else if (sscanf(line, "save %32767s", text) == 1 || sscanf(line, "load %32767s", text) == 1)
        {
            bool save = line[0] == 's';
            struct VFile *file = VFileOpen(text, save ? O_CREAT | O_TRUNC | O_RDWR : O_RDONLY);

            printf("%d", save ? mCoreSaveStateNamed(core, file, SAVESTATE_RTC) : mCoreLoadStateNamed(core, file, SAVESTATE_RTC));
            file->close(file);
        }
        putchar('\n');
        fflush(stdout);
    }
    core->deinit(core);
    return 0;
}
