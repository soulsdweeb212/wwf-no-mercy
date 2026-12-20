#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Quad;

typedef struct {
    Quad cur;
    Quad next;
} Corner;

#ifdef TARGET_PC
/* PC: the parameter of func_800E9908_ovl1's definition, which the PC version below passes. */
s32 func_800E9908_ovl1(s32);
#else
s32 func_800E9908_ovl1(void);
#endif
extern s32 D_80105814;
extern Corner D_80105B18[3];
extern s16 D_80105B48;
extern s16 D_80105B4A;
extern s16 D_80105B4C;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_80106450[4], D_80106620[4] and D_80106688[4] (one entry for each wrestler); the N64's
 * name D_80106690 is entry 2 of D_80106688 (pc_rules 3.8), and entry 0 of D_80106450 is written [0]. */
#define D_80106690 D_80106688[2]
#else
extern s32 D_80106450;
extern s32 D_80106620[];
extern s32 D_80106690;
#endif
extern s32 D_801066DC;

/* func_800E99D0_ovl1 - name: setupCorners(code)
 *
 * Sets the three entries of D_80105B18 (a current and a next set of four s16 each) and D_80105B48..D_80105B4C,
 * D_80106450, D_80106690 and D_80106620 from the flags lookupEntry(code) returns (bits 0x800 to 0x4000 and the low
 * byte), then copies each next set to the current one.
 *
 * Worth knowing:
 *   - The N64 function takes no parameter and calls func_800E9908_ovl1 with none: it gets the a0 of this function's
 *     caller (func_800E9C50_ovl1 and func_800EA774_ovl1 pass one argument).
 *   - What the three entries place is not known ("corners" is a guess).
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameter, and calls func_800E9908_ovl1 with none: that gets the a0 of this function's
 * caller, which is still in a0 (no instruction before the jal writes it; both callers pass one argument). The PC
 * takes it and passes it on. */
void func_800E99D0_ovl1(s32 arg0) {
    s32 flags = func_800E9908_ovl1(arg0);
    s32 r;
    s32 i;

    if (flags & 0x1000) {
        D_80105814 |= 0x01000000;
    }
    if (flags & 0x4000) {
        D_80105B48 = 0xC8;
        D_80105B4C = -0x200;
    } else {
        D_80105B48 = 0x28;
        D_80105B4C = -0x280;
    }
    if (flags & 0x2000) {
        D_80105B4A = 0;
    } else {
        D_80105B4A = 0x40;
    }
    r = flags & 0xFF;
    D_80106450[0] = r;
    D_80105B18[0].next.x = D_80105B18[1].next.x = D_80105B18[2].next.x = 0;
    D_80105B18[0].next.y = D_80105B18[1].next.y = D_80105B18[2].next.y = 0;
    D_80105B18[1].next.z = D_80105B18[2].next.z = -r;
    D_80105B18[0].next.z = r;
    D_80105B18[0].next.w = -0x400;
    D_80106690 = 0x400;
    D_80105B18[1].next.w = 0x400;

    if (flags & 0x800) {
        if (D_801066DC & 0x100) {
            D_80105B18[2].next.w = -0x400;
        } else {
            D_80105B18[2].next.w = 0x400;
        }
        if (D_801066DC & 0x200) {
            D_80105B18[0].next.z = r;
            D_80105B18[1].next.z = -r;
            D_80105B18[2].next.z = 0;
        } else {
            D_80105B18[0].next.w = -0x2AB;
            D_80105B18[1].next.w = -0x555;
            D_80105B18[0].next.x = 0x32;
            D_80105B18[1].next.x = -0x32;
            D_80105B18[1].next.z = D_80106450[0];
            D_80105B18[2].next.z = -D_80106450[0];
        }
    } else {
        if (D_801066DC & 0x200) {
            D_80105B18[0].next.w = 0x400;
        }
        if (D_801066DC & 0x100) {
            D_80105B18[1].next.w = -0x400;
        }
    }
    for (i = 0; i < 3; i++) {
        D_80105B18[i].cur.w = D_80105B18[i].next.w;
        D_80105B18[i].cur.x = D_80105B18[i].next.x;
        D_80105B18[i].cur.y = D_80105B18[i].next.y;
        D_80105B18[i].cur.z = D_80105B18[i].next.z;
        D_80106620[i] = -2;
    }
}
#else
void func_800E99D0_ovl1(void) {
    s32 flags = func_800E9908_ovl1();
    s32 r;
    s32 i;

    if (flags & 0x1000) {
        D_80105814 |= 0x01000000;
    }
    if (flags & 0x4000) {
        D_80105B48 = 0xC8;
        D_80105B4C = -0x200;
    } else {
        D_80105B48 = 0x28;
        D_80105B4C = -0x280;
    }
    if (flags & 0x2000) {
        D_80105B4A = 0;
    } else {
        D_80105B4A = 0x40;
    }
    r = flags & 0xFF;
    D_80106450 = r;
    D_80105B18[0].next.x = D_80105B18[1].next.x = D_80105B18[2].next.x = 0;
    D_80105B18[0].next.y = D_80105B18[1].next.y = D_80105B18[2].next.y = 0;
    D_80105B18[1].next.z = D_80105B18[2].next.z = -r;
    D_80105B18[0].next.z = r;
    D_80105B18[0].next.w = -0x400;
    D_80106690 = 0x400;
    D_80105B18[1].next.w = 0x400;

    if (flags & 0x800) {
        if (D_801066DC & 0x100) {
            D_80105B18[2].next.w = -0x400;
        } else {
            D_80105B18[2].next.w = 0x400;
        }
        if (D_801066DC & 0x200) {
            D_80105B18[0].next.z = r;
            D_80105B18[1].next.z = -r;
            D_80105B18[2].next.z = 0;
        } else {
            D_80105B18[0].next.w = -0x2AB;
            D_80105B18[1].next.w = -0x555;
            D_80105B18[0].next.x = 0x32;
            D_80105B18[1].next.x = -0x32;
            D_80105B18[1].next.z = D_80106450;
            D_80105B18[2].next.z = -D_80106450;
        }
    } else {
        if (D_801066DC & 0x200) {
            D_80105B18[0].next.w = 0x400;
        }
        if (D_801066DC & 0x100) {
            D_80105B18[1].next.w = -0x400;
        }
    }
    for (i = 0; i < 3; i++) {
        D_80105B18[i].cur.w = D_80105B18[i].next.w;
        D_80105B18[i].cur.x = D_80105B18[i].next.x;
        D_80105B18[i].cur.y = D_80105B18[i].next.y;
        D_80105B18[i].cur.z = D_80105B18[i].next.z;
        D_80106620[i] = -2;
    }
}
#endif
