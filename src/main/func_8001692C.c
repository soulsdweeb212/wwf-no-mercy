#include "common.h"

typedef struct { u8 pad[0x10]; } S10;
typedef struct { u8 pad[0x14]; } S14;
typedef struct { u8 pad[0x24]; } S24;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D514 */
void func_8000D514(void *, void *, s16);
#endif
void func_8000D688(void *, s16, s16);
void func_8000DDA4(void *);
void func_8000E6D0(s32, s32, s32, s32);
void func_8000E70C(void);
void func_8001089C(void *, s32, s32);
extern s16 *D_80048418[2];
extern s16 **D_80048460[2];
extern u16 D_80048468[4];
extern s32 D_800484EC;
#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays, whose records are larger than on the N64 */
extern u8 D_80076578[];
extern S24 D_800765A0[4][4];
extern S14 D_800767E0[4][4];
extern S10 D_80076920[2][2][5];
extern S10 D_80076A60[2][11];
#endif

void func_8001692C(s16 arg0) {
    u32 i, j, k;

    if (D_800484EC == 0) {
        D_800484EC = 1;
        if (arg0) {
            func_8000E6D0(0x80, 0x80, 0x80, 0xFF);
        } else {
            func_8000E70C();
        }
        func_8001089C(D_80076578, 0x62E, 0x350);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 11; j++) {
                func_8000D514(&D_80076A60[i][j], D_80076578, D_80048418[i][j]);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 5; k++) {
                    func_8000D514(&D_80076920[i][j][k], D_80076578, D_80048460[i][j][k]);
                }
            }
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                func_8000D688(&D_800767E0[i][j], D_80048468[j] + 1, D_80048468[j]);
            }
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                func_8000DDA4(&D_800765A0[i][j]);
            }
        }
    }
}
