#include "common.h"

typedef struct {
    u8 pad0[0x101];
    s8 unk101;
} Game;

typedef struct {
    u8 unk0;
    s8 unk1;
} S80091CB4;

typedef struct {
    u8 pad0[2];
    u8 unk2[2];
    u8 unk4[2];
    u8 pad6[0x2E];
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

extern Game D_800A9478;
#ifdef TARGET_PC /* PC: the byte at D_80091CB4 + 1 is D_80091CB5, an s8 [4] of its own (overlay 1's and 2's files) */
extern s8 D_80091CB5[4];
#else
extern S80091CB4 D_80091CB4;
#endif
extern S800A3E48 D_800A3E48;
extern s32 D_801056E0;
extern s32 D_801064B0[];
extern s32 D_80106660[];
extern s32 D_8015833C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(s32);
#endif
s32 func_8000AE78(s32);
void func_80025C98(s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 and func_800DD614_ovl1 */
u8 func_800D9AB0_ovl1(s32, s32, s32);
void func_800DD614_ovl1(s32, s32, s32, s32, s32);
#endif
void func_800E3664_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

s32 func_8010B254_ovl3(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;

    D_801064B0[arg0] = -1;
    if (arg3 >= 6 && D_801056E0 != -1) {
        if (D_801056E0 == -2) {
            D_8015833C = 1;
            func_800DD614_ovl1(func_8000AE78(arg1) | ((((arg2 & 3) << 8) | 0x31) << 8), 0, 0, 0, 4);
        }
        if ((arg2 & 0x1F00) == 0x1F00) {
            arg2 &= ~0x1F00;
            func_80025C98(0, 0, -1);
#ifdef TARGET_PC /* PC: D_80091CB5, as above */
            D_80091CB5[0] = -1;
#else
            D_80091CB4.unk1 = -1;
#endif
            if (func_801091F0_ovl3() == 8) {
                n = D_800A9478.unk101;
                if (n < 7 && func_800D9AB0_ovl1(8, n, 0) != 0) {
                    func_800E3664_ovl1();
                    if ((func_8000AE38(D_800A3E48.unk68[n].unk2[0]) == arg1 && D_800A3E48.unk68[n].unk4[0] == (arg2 & 3))
                        || (func_8000AE38(D_800A3E48.unk68[n].unk2[1]) == arg1 && D_800A3E48.unk68[n].unk4[1] == (arg2 & 3))) {
                        func_80025C98(0, 0, n);
                    }
                }
            }
        }
        arg3 = 6;
        D_801064B0[arg0] = arg1;
        D_80106660[arg0] = arg2;
    }
    return arg3;
}
