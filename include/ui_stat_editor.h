#ifndef GUARD_UI_STAT_EDITOR_H
#define GUARD_UI_STAT_EDITOR_H

// EV/IV editor (docs/plans/ev-editor.md). Full-screen, opened from a script:
// special OpenStatEditor with VAR_0x8004 = party slot (from ChoosePartyMon)
// and VAR_0x8005 = STAT_EDITOR_LOCK_* bits (a locked column is shown but
// cannot be edited; TRUE = IVs locked, the EV-only mode), then waitstate. It
// returns to the field and resumes the script.
#define STAT_EDITOR_LOCK_IVS (1 << 0)
#define STAT_EDITOR_LOCK_EVS (1 << 1)

void OpenStatEditor(void);

#endif // GUARD_UI_STAT_EDITOR_H
