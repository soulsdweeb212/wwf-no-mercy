#include "common.h"

typedef struct {
    f32 x, y, z;
    f32 rot;
    s32 unk10;
} View;

typedef struct {
    f32 eyeX, eyeY, eyeZ;
    f32 atX, atY, atZ;
} Camera;

u16 func_80116130(void);
f32 func_8000567C(f32);
f32 sqrtf(f32);
s16 func_800147DC(f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011AE8 and func_800ED8F8 */
s32 func_800ED8F8(u16);
u16 func_80011AE8(s16);
#endif
s32 func_80036110(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ED844 */
s32 func_800ED844(u16);
#endif
f32 func_800055D8(f32, f32);
f32 func_80036460(f32);
f32 func_80034EF0(f32);
f32 func_800E284C(f32);
void func_800E27C0(f32 *, f32 *);
void func_800E2284(Camera *);

extern s16 D_80144CB2;
extern s16 D_80144CB4;
extern u16 D_80144CB6;
extern u16 D_80158EA2;
extern f32 D_80158EA4;
extern View D_80158EC0[];
extern f32 D_80159020;
extern f32 D_80159024;
extern f32 D_80159028;
extern f32 D_8015902C;
extern f32 D_80159030;
extern f32 D_80159034;
extern f32 D_80159038;
extern f32 D_8015903C;
extern f32 D_80159040;
extern f32 D_80159044;
extern f32 D_80159048;
extern f32 D_8015904C;
extern f32 D_80159050;
extern Camera D_80159058;
#ifdef TARGET_PC
/* PC: D_800A1140 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1140 ((f32 (*)[713])(D_800A1130 + 0x10))
#else
extern f32 D_800A1140[][713];
#endif

void func_800E38A4(s16 arg0, u16 *ids) {
    f32 x, y, z;
    f32 d;
    f32 df;
    f32 t;
    f32 cx, cy, cz;
    f32 ex, ey, ez;
    s16 flag;
    u16 m;
    u16 bits;
    u32 i;
    s16 k;

    x = func_8000567C(D_80158EC0[ids[0]].x - D_80158EC0[ids[1]].x) * 1.1;
    y = func_8000567C(D_80158EC0[ids[0]].y - D_80158EC0[ids[1]].y);
    z = func_8000567C(D_80158EC0[ids[0]].z - D_80158EC0[ids[1]].z);
    if (z < x) {
        d = x;
    } else {
        d = z;
    }
    if (d < y) {
        d = y;
    }
    cx = (D_80158EC0[ids[0]].x + D_80158EC0[ids[1]].x) * 0.5;
    cy = (D_80158EC0[ids[0]].y + D_80158EC0[ids[1]].y) * 0.5;
    cz = -(D_80158EC0[ids[0]].z + D_80158EC0[ids[1]].z) * 0.5;
    d *= 0.02;
    if (d < 5.0) {
        if (y < 150.0) {
            t = 2.0f;
        } else {
            t = 4.0f;
        }
    } else if (cz >= -280.0) {
        if (d < 12.0) {
            t = 8.0f;
        } else if (d < 19.0) {
            cx *= 0.5;
            cz *= 0.5;
            t = 16.0f;
        } else {
            cx = cz = 0.0f;
            t = 21.0f;
        }
    } else {
        t = d * 0.8;
    }
    if (!(arg0 & 0x80)) {
        D_80159020 = D_80159020 - (D_80159020 - t) * 0.1;
    } else {
        D_80159020 = t;
    }
    d = sqrtf(x * x + z * z);
    flag = (func_800147DC(D_80158EC0[ids[0]].x, D_80158EC0[ids[0]].z) == 0) |
           (func_800147DC(D_80158EC0[ids[1]].x, D_80158EC0[ids[1]].z) == 0);
    if (arg0 != 0) {
        if (D_80144CB6 == 0 || D_80144CB4 != (arg0 & 0x3F)) {
            D_80158EA2 = 0;
            D_80144CB4 = arg0 & 0x3F;
            D_80144CB6 = 1;
        } else {
            D_80158EA2++;
        }
    } else {
        m = func_80116130();
        bits = 0;
        for (i = 0; i < 2; i++) {
            if ((m >> func_800ED8F8(ids[i])) & 1) {
                bits |= func_80011AE8(ids[i]);
            }
        }
        if (bits != 0) {
            if (D_80144CB6 == 0) {
                D_80144CB6 = 1;
                if (bits >= 9) {
                    D_80144CB4 = 0;
                    if (bits == 9) {
                        D_80144CB4 = func_80036110() % 4 + 15;
                    }
                } else {
                    do {
                        k = func_80036110() % 5 + 7;
                        D_80144CB4 = k;
                    } while (k == D_80144CB2);
                    D_80144CB2 = k;
                    if (bits == 8) {
                        if ((func_800ED844(ids[0]) | func_800ED844(ids[1])) & 0x10) {
                            if (D_80144CB4 == 10) {
                                D_80144CB4 = 13;
                            }
                            if (func_800ED844(ids[0]) & 0x10) {
                                D_80158EA4 = func_800055D8(D_80158EC0[ids[0]].x - D_80158EC0[ids[1]].x, -z);
                            } else {
                                D_80158EA4 = func_800055D8(D_80158EC0[ids[1]].x - D_80158EC0[ids[0]].x, -z);
                            }
                        } else {
                            D_80144CB6 = 0;
                            D_80144CB4 = 0;
                        }
                    } else if (d > 180.0) {
                        D_80144CB4 = 0;
                    }
                }
                D_80158EA2 = 0;
            } else {
                D_80158EA2++;
            }
        } else {
            D_80144CB6 = 0;
            D_80144CB4 = 0;
        }
    }
    switch (D_80144CB4) {
    case 1:
        ex = cx - 380.0f;
        ey = 300.0f;
        ez = cz + 380.0f;
        break;
    case 2:
        ex = cx - 600.0f;
        ey = 500.0f;
        ez = cz + 600.0f;
        break;
    case 3:
        ex = cx - 700.0f;
        ey = 800.0f;
        ez = cz + 700.0f;
        break;
    case 4:
        ex = cx - 100.0f;
        ey = 400.0f;
        ez = cz + 300.0f;
        if (!flag) {
            ey = 130.0f;
        }
        break;
    case 5:
        cx = D_80159030 = 0.0f;
        cy = D_80159034 = 200.0f;
        cz = D_80159038 = 0.0f;
        ex = D_80159024 = -500.0f;
        ey = D_80159028 = 500.0f;
        ez = D_8015902C = -500.0f;
        break;
    case 6:
        ex = 250.0f;
        ey = 350.0f;
        ez = ex;
        break;
    case 7:
        ex = cx + 100.0f;
        ey = cy + 300.0f;
        ez = cz + 200.0f;
        break;
    case 8:
        ex = cx + 400.0f;
        ey = 300.0f;
        ez = cz;
        if (!flag) {
            ey = 200.0f;
        }
        break;
    case 9:
        ex = cx - 400.0f;
        ey = 300.0f;
        ez = cz + 100.0f;
        if (!flag) {
            ey = 150.0f;
        }
        break;
    case 10:
        ex = cx;
        ey = 400.0f;
        ez = cz + 300.0f;
        if (!flag) {
            ey = 130.0f;
        }
        break;
    case 11:
        ex = cx;
        ez = cz + 100.0f;
        if (!flag) {
            ey = 700.0f - cy;
        } else {
            ey = 400.0f;
        }
        break;
    case 12:
        ex = cx + 10.0f;
        ez = cz + 100.0f;
        if (!flag) {
            ey = 180.0f - cy;
            if (ey < 60.0f) {
                ez = cz + 300.0f - cy;
            } else {
                ey = 400.0f;
            }
            if (D_80158EA2 > 40) {
                D_80144CB4 = func_80036110() % 5 + 7;
            }
        } else {
            ey = 400.0f;
        }
        break;
    case 13:
        ex = cx + func_80036460(D_80158EA4) * 300.0f;
        ez = cz - func_80034EF0(D_80158EA4) * 300.0f;
        ey = 400.0f;
        if (!flag) {
            ey = 130.0f;
        }
        break;
    case 14:
        cz = 30.0f - D_80158EC0[1].z;
        cy = D_80158EC0[1].y;
        ey = 50.0f - cy;
        cx = D_80158EC0[1].x;
        ex = cx;
        ez = cz + 20.0f;
        break;
    case 15:
        if (cy >= 230.0f) {
            ex = cx + 200.0f;
            ey = 120.0f;
            ez = cz + 200.0f;
        } else {
            ex = cx;
            ey = 400.0f;
            ez = cz + 400.0f;
        }
        break;
    case 16:
        ex = cx;
        ey = cy + 400.0f;
        ez = cz + 200.0f;
        break;
    case 17:
        ey = 150.0f;
        if (cz >= 0.0f) {
            ex = 0.0f;
            ez = 430.0f;
        } else {
            if (cx >= 0.0f) {
                ex = 430.0f;
            } else {
                ex = -430.0f;
            }
            ez = 0.0f;
        }
        break;
    case 18:
        if (cy >= 230.0f) {
            if (cx >= 0.0f) {
                ex = 430.0f;
            } else {
                ex = -430.0f;
            }
            ey = 600.0f;
            if (cz >= 0.0f) {
                ez = 430.0f;
            } else {
                ez = -430.0f;
            }
        } else {
            if (cx >= 0.0f) {
                ex = 480.0f;
            } else {
                ex = -480.0f;
            }
            ey = 120.0f;
            ez = cz + 150.0f;
        }
        break;
    default:
        if (func_800147DC(cx, cz) == 0) {
            cx *= 0.9;
            cz *= 0.9;
        }
        ey = D_80159020 * 40.0f + 200.0f;
        ez = cz + 350.0f + D_80159020 * 80.0f;
        ex = cx;
        if (((D_800A1140[ids[0]][0] == 0.0f && D_80158EC0[ids[0]].z >= 280.0) ||
             (D_800A1140[ids[1]][0] == 0.0f && D_80158EC0[ids[1]].z >= 280.0)) &&
            (D_80158EC0[ids[0]].z <= 400.0 || D_80158EC0[ids[1]].z <= 400.0)) {
            ey += 200.0f;
            ez -= 200.0f;
            cz += 50.0f;
            cz *= 1.3;
        }
        break;
    }
    x = func_800E284C(func_800055D8(D_80159024 - D_80159030, D_8015902C - D_80159038));
    y = func_800E284C(func_800055D8(ex - cx, ez - cz));
    df = x - y;
    if (df > 3.141592653589793) {
        df -= 6.283185307179586;
    } else if (df < -3.141592653589793) {
        df += 6.283185307179586;
    }
    if (func_8000567C(df) > 1.5707963267948966) {
        y += df * 0.5;
        d = sqrtf((ex - cx) * (ex - cx) + (ez - cz) * (ez - cz));
        ex = cx + d * func_80036460(y);
        ez = cz + d * func_80034EF0(y);
    } else if (x != 0.0 && D_80144CB4 == 0) {
        D_80144CB4 = 19;
    }
    x = D_80159024 - ex;
    y = D_80159034 - cy;
    z = D_8015902C - ez;
    if (D_80144CB4 >= 4 || sqrtf(x * x + y * y + z * z) >= 80.0f) {
        D_8015903C = ex;
        D_80159040 = ey;
        D_80159044 = ez;
        D_80159048 = cx;
        D_8015904C = cy;
        D_80159050 = cz;
    }
    if (cy >= 250.0f) {
        D_8015904C = cy * 1.15;
    }
    if (!(arg0 & 0x80)) {
        func_800E27C0(&D_8015903C, &D_80159024);
        func_800E27C0(&D_80159040, &D_80159028);
        func_800E27C0(&D_80159044, &D_8015902C);
        func_800E27C0(&D_80159048, &D_80159030);
        func_800E27C0(&D_8015904C, &D_80159034);
        func_800E27C0(&D_80159050, &D_80159038);
    } else {
        D_80159024 = D_8015903C;
        D_80159028 = D_80159040;
        D_8015902C = D_80159044;
        D_80159030 = D_80159048;
        D_80159034 = D_8015904C;
        D_80159038 = D_80159050;
    }
    D_80159058.eyeX = D_80159024;
    D_80159058.eyeY = D_80159028;
    D_80159058.eyeZ = D_8015902C;
    D_80159058.atX = D_80159030;
    D_80159058.atY = D_80159034;
    D_80159058.atZ = D_80159038;
    func_800E2284(&D_80159058);
}
