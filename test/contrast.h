#ifndef GUARD_TEST_CONTRAST_H
#define GUARD_TEST_CONTRAST_H

// Relative luminance of WCAG 2 (https://www.w3.org/TR/WCAG22/#dfn-relative-luminance)
// times 10000; the table is its sRGB curve for the 32 levels of a channel.
static inline u32 Luminance(u16 color)
{
    static const u16 sLinear[32] = {
        0, 25, 54, 95, 151, 223, 311, 417, 542, 685, 849, 1034, 1240, 1468, 1720, 1994,
        2293, 2616, 2964, 3338, 3738, 4165, 4619, 5100, 5610, 6148, 6715, 7312, 7938, 8595, 9282, 10000,
    };
    return (2126 * sLinear[color & 31] + 7152 * sLinear[(color >> 5) & 31] + 722 * sLinear[(color >> 10) & 31]) / 10000;
}

// Contrast ratio times 10: 45 is WCAG's 4.5:1 for text, 30 its 3:1 for large
// text and the parts of an interface.
static inline u32 Contrast(u16 a, u16 b)
{
    u32 la = Luminance(a) + 500, lb = Luminance(b) + 500;
    return la > lb ? la * 10 / lb : lb * 10 / la;
}

#endif // GUARD_TEST_CONTRAST_H
