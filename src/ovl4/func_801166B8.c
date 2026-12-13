#include "common.h"

typedef struct {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x1C];
    s16 unkA0;
    char padA2[0x47];
    u8 unkE9;
    char padEA[0x358 - 0xEA];
} Man;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Timer;
typedef struct {
    char pad0[6];
    s8 unk6;
} Rules;
extern Man D_80159990[];
extern Rules D_800A945C;
extern Timer D_801591EC;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_80146568[];
extern s32 D_80159204;
extern s32 D_80159628;
extern u8 D_80162A80;
extern s32 D_8016B578;
extern s32 D_8016B594;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_800E0F14(void);
void func_800E0FB4(s16);
s32 func_800ED9C4(void);
s32 func_80117438(s32, s32);
void func_80117EB0(Man *, s32);
s32 func_80138E30(Timer *, s32);
void func_80138E80(Timer *, s32, s32);

s32 func_801166B8(s32 arg0) {
    s32 i;
    s32 n;
    s32 limit;

    switch (arg0) {
    case 0:
        D_80162A80 = 0;
        if (D_800A945C.unk6 != 0) {
            D_80162A80 |= 1;
        }
        func_801166B8(1);
        return 0;
    case 1:
        func_80138E80(&D_801591EC, 0, 0);
        D_8016B594 = D_80146568[D_800A945C.unk6];
        D_8016B578 = 0;
        D_80162A80 &= ~2;
        func_800E0F14();
        return 0;
    case 2:
        if (D_80162A80 & 1) {
            n = 0;
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unkE9 & 0x10) && !(D_80159990[i].unk82 & 3) && D_80159628 < 10) {
                    n++;
                    break;
                }
            }
            if (n == 0) {
                func_801166B8(1);
                return 0;
            }
            if (func_800ED9C4()) {
                return 0;
            }
            if (D_8016B594 == 0) {
                if (D_800A9950 & 0x80000) {
                    func_800173C0(1);
                    for (i = 0; i < 4; i++) {
                        if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unkE9 & 0x10) && (D_80159990[i].unk82 & 3)) {
                            if (D_80097EC0 & 0x22000) {
                                if (i < 2) {
                                    if (((D_80159990[2].unkE9 & 0x10) && !(D_80159990[2].unk82 & 3))
                                        || ((D_80159990[3].unkE9 & 0x10) && !(D_80159990[3].unk82 & 3) && D_80159990[3].unkA0 != -1)) {
                                        func_80117EB0(NULL, i);
                                    }
                                } else if (((D_80159990[0].unkE9 & 0x10) && !(D_80159990[0].unk82 & 3))
                                           || ((D_80159990[1].unkE9 & 0x10) && !(D_80159990[1].unk82 & 3))) {
                                    func_80117EB0(NULL, i);
                                }
                            } else {
                                func_80117EB0(NULL, i);
                            }
                        }
                    }
                    func_801166B8(1);
                    break;
                }
                n = func_80117438(0x80000, 0);
                if (n == 1) {
                    func_800173C0(1);
                }
                return n;
            }
            if (!(D_80097EC0 & 0x80000) && D_80159204 == -1) {
                func_80138E30(&D_801591EC, 0x1E);
                limit = D_8016B594;
                if (limit < 3) {
                    limit = 4;
                } else {
                    limit = (limit < 6) ? 3 : 2;
                }
                if (D_801591EC.unk4 == limit) {
                    func_801166B8(3);
                }
                return 0;
            }
            return 0;
        }
        return 0;
    case 3:
        func_80138E80(&D_801591EC, 0, 0);
        D_8016B578++;
        D_8016B594--;
        func_800E0FB4(D_8016B578);
        if (D_8016B578 > 0) {
            D_80162A80 |= 2;
        }
        return 0;
    }
    return 0;
}
