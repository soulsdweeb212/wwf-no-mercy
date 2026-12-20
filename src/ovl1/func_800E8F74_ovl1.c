#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[2];
    s16 unk10A;
} S800A9478;

void func_8000BA58(s32);
void func_800E31C4_ovl1(s32);
#ifdef TARGET_PC
/* PC: func_801091F0_ovl3 returns an s8, as its definition does. */
s8 func_801091F0_ovl3(void);
#else
s32 func_801091F0_ovl3(void);
#endif
void func_80110FD0_ovl3(s32, s32);
s32 func_8012E2F4_ovl3(s32);
void func_80137714_ovl3(s32);
void func_801392F0_ovl3(void);
void func_80139DCC_ovl3(void);
void func_8013BA38_ovl3(void);
void func_8013CD50_ovl3(s32);
extern s16 D_800457A4;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;
extern S800A9478 D_800A9478;
extern s32 D_80104C00;
#ifdef TARGET_PC
/* PC: overlay 2 uses 0x801581C0 and 0x8015832C for memory of its own (inside D_80152750); this file means overlay 3's
 * variables, which it reaches only beside overlay 3, the menus (pc_rules 3.9; port_decls.h declares them). */
#define D_801581C0 D_801581C0_ovl3
#define D_8015832C D_8015832C_ovl3
#else
extern s16 D_801581C0;
extern s16 D_8015832C;
#endif

/* func_800E8F74_ovl1 - name: finishPakAction()
 *
 * Acts on the answer D_800A9418 of the dialog D_800A93C4 (0x401 to 0x40A): restores D_800457A4, calls the menus'
 * functions of overlay 3 (func_80110FD0_ovl3, func_8012E2F4_ovl3, func_80137714_ovl3, func_801392F0_ovl3,
 * func_80139DCC_ovl3, func_8013BA38_ovl3, func_8013CD50_ovl3), sets D_80104C00 to 0x413, and counts D_8015832C down.
 *
 * Worth knowing:
 *   - It runs only while the menus (overlay 3) are loaded (inferred from the calls).
 *   - "Pak" is inferred from the dialogs around it (func_800E91D0_ovl1 lists the Controller Pak's files).
 */
void func_800E8F74_ovl1(void) {
    switch (D_800A93C4) {
    case 0x401:
    case 0x402:
        D_800457A4 = D_800A10D4;
        break;
    case 0x403:
        if (D_800A9418 < 0) {
            D_801581C0 = 0;
            if (D_8015832C > 0) {
                D_8015832C--;
            }
        } else {
            D_801581C0 = 0;
            if (func_801091F0_ovl3() == 1 && (D_800A9478.unk104 & 0x10000) && D_800A9478.unk10A >= 5) {
                D_801581C0 = func_8012E2F4_ovl3(0);
            } else {
                func_80110FD0_ovl3(0x1A, 1);
                D_801581C0 = 0x1A;
            }
            D_800A872C = 0x71;
            D_800A10D4 = 0;
        }
        break;
    case 0x404:
        if (D_800A9418 > 0) {
            func_8000BA58(D_800A10D4 & 0xFFF);
            func_800E31C4_ovl1(D_800A10D4 & 0xFFF);
        }
        if (D_800A10D4 & 0x8000) {
            D_800457A4 = 0x1B;
        } else {
            D_800457A4 = 0x1A;
        }
        func_80137714_ovl3(D_800457A4);
        break;
    case 0x407:
        if (D_800A9418 > 0) {
            func_80139DCC_ovl3();
            D_80104C00 = 0x413;
            func_801392F0_ovl3();
        } else if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    case 0x408:
        if (D_800A9418 > 0) {
            D_80104C00 = 0x413;
        } else if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    case 0x409:
        if (D_800A9418 > 0) {
            func_8013BA38_ovl3();
            D_80104C00 = 0x413;
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    case 0x40A:
        if (D_800A9418 > 0) {
            func_8013CD50_ovl3(D_800A10D4);
            D_80104C00 = 0x413;
        }
        break;
    default:
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    }
}
