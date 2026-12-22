#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015832C_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#endif

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x24BD];
    s8 unk24BD;
} S800A1974;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry. D_80158FA4 is +0x14 of screen 10 of D_80158360, the address of its
 * entries (docs/port.md, "Names inside other objects"). */
typedef MenuEntry Part;
#define D_80158FA4 (D_80158360[10].unk14)
#else
typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
} Part;
#endif

extern s16 D_800457A4;
extern s16 D_800457A6;
extern s32 D_80158344;
#ifndef TARGET_PC /* on PC, a field of D_80158360 (above) */
extern Part *D_80158FA4;
#endif
extern S800A10E4 D_800A10E4;
extern S800A945C D_800A945C;
#ifdef TARGET_PC /* PC: the s8 at D_800A1974 + 0x24BD is the variable D_800A3E31 (D_800A1974 ends at + 0x244C) */
extern s8 D_800A3E31;
#else
extern S800A1974 D_800A1974;
#endif
extern s16 D_8015832C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80109928_ovl3(s32);
s32 func_8010A19C_ovl3(void);
void func_80110FD0_ovl3(s32, s32);
void func_8012D2EC_ovl3(s32);
s32 func_80130D54_ovl3(void);
s32 func_80138360_ovl3(void);
s32 func_8013977C_ovl3(s32);
s32 func_80139A44_ovl3(s32);
s32 func_800EEE28_ovl1(void);

s32 func_8010A2E8_ovl3(void) {
    s32 r;

    if (D_800457A6 == 0xB) {
        r = func_8010A19C_ovl3();
    } else {
        switch (func_801091F0_ovl3()) {
        case 3:
            D_80158344 = func_80138360_ovl3();
            r = func_80130D54_ovl3();
            while (func_80109928_ovl3(D_80158FA4->unk4C) != 0) {
            }
            break;
        case 2:
            r = func_80139A44_ovl3(func_80138360_ovl3());
            break;
        case 8:
            r = func_800EEE28_ovl1();
            if (r == 0x1A) {
                func_80110FD0_ovl3(0x1A, 0);
            }
            break;
        case 7:
            if (D_800457A4 != 0x18) {
                if (D_800A10E4.unk8 != 0) {
                    r = func_8013977C_ovl3(1);
                } else {
                    r = func_8013977C_ovl3(0);
                }
                break;
            }
            /* fallthrough */
        default: {
            S800A945C *q = &D_800A945C;

            func_8012D2EC_ovl3(q->unk4);
            r = q->unk4;
#ifdef TARGET_PC /* PC: D_800A3E31, as above */
            D_800A3E31 = -r;
#else
            D_800A1974.unk24BD = -r;
#endif
            q->unk5 = q->unk4 - 2;
            break;
        }
        }
    }
    D_8015832C = 0;
    return r;
}
