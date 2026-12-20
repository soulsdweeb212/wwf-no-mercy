#include "common.h"

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[0x2E];
} Unk800A3EB0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(u8);
#endif
s32 func_800ECEC8_ovl1(s32);
#ifdef TARGET_PC
/* PC: D_800A3EB0 is +0x68 of the object at D_800A3E48, its seven rows of 0x34 bytes; only that object is a variable
 * (docs/port.md, "Names inside other objects"). */
typedef struct {
    u8 pad0[0x68];
    Unk800A3EB0 unk68[7];
} S800A3E48;
extern S800A3E48 D_800A3E48;
#define D_800A3EB0 D_800A3E48.unk68
#else
extern Unk800A3EB0 D_800A3EB0[];
#endif

/* func_800ED15C_ovl1 - name: rowPickCode(row)
 *
 * The code (id & 0xFFF | costume << 12) of the wrestler kept for row row in D_800A3EB0 (row 7: the second wrestler
 * of row 1), or 0 when the row is not open (isRowOpen).
 */
s32 func_800ED15C_ovl1(s32 arg0) {
    s32 ret = 0;
    s32 idx = 1;
    Unk800A3EB0 *p;

    if (arg0 != 7) {
        idx = arg0;
    }
    if (func_800ECEC8_ovl1(idx) != 0) {
        p = &D_800A3EB0[idx];
        if (arg0 == 7) {
            ret = (func_8000AE38(p->unk3) & 0xFFF) | (p->unk5 << 12);
        } else {
            ret = (func_8000AE38(p->unk2) & 0xFFF) | (p->unk4 << 12);
        }
    }
    return ret;
}
