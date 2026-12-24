#include "common.h"

#ifdef TARGET_PC
/* PC: the types of the definitions: both return the address of the text lines D_80156770, or NULL. */
u8 *func_80113644_ovl3(s32 unused, s32 page);
u8 *func_80113700_ovl3(s32 arg0, s32 arg1);
#else
s32 func_80113644_ovl3(s32, s32);
s32 func_80113700_ovl3(s32, s32);
#endif

/* func_80113814_ovl3 - name: textLinesFor(kind, page)
 *
 * The six text lines of D_80156770 for the low byte of kind: 0x40 from func_80113644_ovl3 (numbers by page), 0x44,
 * 0x45, 0x48 and 0x49 from func_80113700_ovl3's tables 3, 4, 6 and 5, any other from table 2. Returns D_80156770, or
 * NULL.
 *
 * Worth knowing:
 *   - func_801212D8_ovl3 and func_8013E47C_ovl3 draw the lines (inferred: a menu's help box).
 *   - The C returns the address in an s32.
 */
#ifdef TARGET_PC
/* PC: the N64 version returns in an s32 what func_80113644_ovl3 and func_80113700_ovl3 return, the address of the
 * text lines D_80156770 or NULL (v0 passes through unchanged); the PC returns it as a pointer. */
u8 *func_80113814_ovl3(s32 kind, s32 page) {
    kind &= 0xFF;
    switch (kind) {
    case 0x40:
        return func_80113644_ovl3(kind, page);
    case 0x44:
        return func_80113700_ovl3(3, page);
    case 0x45:
        return func_80113700_ovl3(4, page);
    case 0x48:
        return func_80113700_ovl3(6, page);
    case 0x49:
        return func_80113700_ovl3(5, page);
    default:
        return func_80113700_ovl3(2, page);
    }
}
#else
s32 func_80113814_ovl3(s32 arg0, s32 arg1) {
    arg0 &= 0xFF;
    switch (arg0) {
    case 0x40:
        return func_80113644_ovl3(arg0, arg1);
    case 0x44:
        return func_80113700_ovl3(3, arg1);
    case 0x45:
        return func_80113700_ovl3(4, arg1);
    case 0x48:
        return func_80113700_ovl3(6, arg1);
    case 0x49:
        return func_80113700_ovl3(5, arg1);
    default:
        return func_80113700_ovl3(2, arg1);
    }
}
#endif
