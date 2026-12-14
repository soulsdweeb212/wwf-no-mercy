#include "common.h"

typedef struct {
    s16 type;
    s16 timer;
    char pad4[4];
    f32 x, y;
    char pad10[4];
    f32 tx, ty;
    char pad1C[4];
    f32 vx, vy;
} Spring;
extern Spring D_80084410[4][3];
#ifndef TARGET_PC /* on PC, the code uses D_80084000's vtx fields, which D_8008400C names */
extern struct { s32 a; char pad[0xD8]; } D_8008400C[4];
#endif
extern f64 D_80055E38, D_80055E40;
f32 func_8000567C(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80021B10 */
void func_80021B10(s32, s32);
#endif
void func_80022178(void);

void func_80022CEC(void) {
    s32 i, j;
    f32 v;

    func_80022178();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            v = D_80084410[i][j].vx;
            D_80084410[i][j].timer = D_80084410[i][j].timer - 1;
            if (v != 0.0f) {
                D_80084410[i][j].x += v;
                if (D_80084410[i][j].timer <= 0) {
                    if (func_8000567C(D_80084410[i][j].tx = -D_80084410[i][j].tx * 0.6) < 0.1) {
                        D_80084410[i][j].x = 0.0f;
                        D_80084410[i][j].tx = 0.0f;
                        D_80084410[i][j].vx = 0.0f;
                        if (D_80084410[i][j].vy == 0.0f) {
                            D_80084410[i][j].type = 0;
                        }
                    } else {
                        D_80084410[i][j].vx = (D_80084410[i][j].tx - D_80084410[i][j].x) * 0.16666666666666666;
                    }
                }
            }
            v = D_80084410[i][j].vy;
            if (v != 0.0f) {
                D_80084410[i][j].y += v;
                if (D_80084410[i][j].timer > 0) {
                    continue;
                }
                if (D_80084410[i][j].type != 7) {
                    D_80084410[i][j].ty = -D_80084410[i][j].ty * 0.6;
                } else {
                    D_80084410[i][j].ty = -D_80084410[i][j].ty * D_80055E38;
                }
                if (func_8000567C(D_80084410[i][j].ty) < 0.1) {
                    D_80084410[i][j].y = 0.0f;
                    D_80084410[i][j].ty = 0.0f;
                    D_80084410[i][j].vy = 0.0f;
                    if (D_80084410[i][j].vx == 0.0f) {
                        D_80084410[i][j].type = 0;
                    }
                } else if (D_80084410[i][j].type != 7) {
                    D_80084410[i][j].vy = (D_80084410[i][j].ty - D_80084410[i][j].y) * 0.16666666666666666;
                } else {
                    D_80084410[i][j].vy = (D_80084410[i][j].ty - D_80084410[i][j].y) * D_80055E40;
                }
            }
            if (D_80084410[i][j].timer <= 0) {
                if (D_80084410[i][j].type != 7) {
                    D_80084410[i][j].timer = 6;
                } else {
                    D_80084410[i][j].timer = 0xD;
                    if (D_80084410[i][j].ty > 0.0f) {
                        D_80084410[i][j].type = 6;
                    }
                }
            }
        }
#ifdef TARGET_PC
        func_80021B10(D_80084000[i].vtx, i);
#else
        func_80021B10(D_8008400C[i].a, i);
#endif
    }
}
