#include "common.h"

extern s8 D_80047F20[], D_80047F38[];
extern const f64 D_80055C08, D_80055C10, D_80055C18, D_80055C20, D_80055C28;
extern u8 D_80069F24[];
extern u8 D_8006A228[][8], D_8006A248[][8];
extern s16 D_8009EDD4;
#ifdef TARGET_PC
/* PC: these names are inside the object at D_800A1130. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1140 (D_800A1130 + 0x10)
#define D_800A1184 (D_800A1130 + 0x54)
#define D_800A118C (D_800A1130 + 0x5C)
#define D_800A11A8 (D_800A1130 + 0x78)
#define D_800A1200 (D_800A1130 + 0xD0)
#define D_800A1208 (D_800A1130 + 0xD8)
#else
extern u8 D_800A1140[], D_800A1184[], D_800A118C[], D_800A11A8[], D_800A1200[], D_800A1208[];
#endif
typedef struct { u8 key; u8 cmd; } Cmd2;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011D30 */
Cmd2 *func_80011D30(s16);
#endif
void func_80013E40(s32, s32);
void func_80017160(s32, s32);
void func_800172D4(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80017780 */
void func_80017780(s32, s32);
#endif
void func_8002240C(s32, s16, s16, s16);
void func_800225BC(s16, s16, f32);
#define FP(sym, off) (*(f32 *)((sym) + (off)))

void func_80013860(s16 arg0, s32 arg1) {
    Cmd2 *e;
    u32 cnt;
    s32 s4;
    s32 id;
    s32 v, t, q;
    s32 a;
    u8 *p;
    s16 a0, s0, s1, s2;
    f32 ft0, ft1;
    s32 fv1;

#ifdef TARGET_PC
    /* PC: D_80069F24 is a field of D_80069F20's records (port_decls.h, AnimChannel). */
    e = (Cmd2 *)func_80011D30(D_80069F20[arg0].anim);
#else
    e = func_80011D30(*(s16 *)(D_80069F24 + arg0 * 0xC0));
#endif
    if (e == 0) return;
    cnt = 0;
    id = arg0;
    s4 = id * 0xB24;
    for (; cnt < 8; cnt++) {
        a = e[cnt].cmd;
        if ((u8)a != 0 && e[cnt].key == (s16)arg1) {
            if ((u8)a < 0xAA) {
                if (D_8009EDD4 != 0) func_80017780(id, a | 0x100);
            } else if ((u8)a < 0xB0) {
                func_800172D4(id, a - 0xAA);
            } else if ((u8)a < 0xC8) {
                func_80017160(id, a - 0xB0);
            } else {
                a &= 0xFF;
                v = a - 0xC8;
                if (v < 0x14) {
                    a0 = D_80047F20[v];
                    if (a0 == 6 && D_80055C08 <= (f64)FP(D_800A1208, s4)) a0 = 0;
                    if (a0 == 0xA && (f64)FP(D_800A1140, s4) == 0.0) a0 = 0;
                    if (a0 > 0) {
                        ft0 = FP(D_800A1200, s4);
                        ft1 = FP(D_800A1208, s4);
                        if (ft1 <= ft0) {
                            s1 = 2;
                            if (-ft1 <= ft0) s1 = 1;
                        } else {
                            s1 = 3;
                            if (-ft1 <= ft0) s1 = 0;
                        }
                        fv1 = (s32)(((f64)-FP(D_800A11A8, s4) + D_80055C10) * D_80055C18);
                        q = fv1 + 2;
                        if (a0 == 9) {
                            s1 = q + 1;
                        } else {
                            t = s1 & 1;
                            if (t != (q & 1)) {
                                if (t != 0) {
                                    s1 = 2;
                                    if (0.0f <= ft1) s1 = 0;
                                } else {
                                    s1 = 3;
                                    if (0.0f <= ft0) s1 = 1;
                                }
                            }
                        }
                        s1 = s1 % 4;
                        if (s1 & 1) ft0 = ft1;
                        if (a0 == 6 && 230.0f <= FP(D_800A1208, s4)) a0 = 0xC;
                        func_800225BC(a0, s1, ft0);
                    }
                } else {
                    s32 w = (s16)(a - 0xDC);
                    if (w >= 0x14) {
                        func_80013E40(id, D_80047F20[w]);
                    } else {
                        if ((s16)(w % 10) == 0) {
                            if (w < 0xA) {
                                func_80013E40(id, 1);
                                func_80013E40(id, 2);
                                func_80013E40(id, 3);
                            } else {
                                func_80013E40(id, 5);
                                func_80013E40(id, 6);
                                func_80013E40(id, 7);
                            }
                        } else {
                            s32 o;
                            if (w < 0xA) {
                                s2 = 2 - ((w - 1) % 3);
                                s0 = (s32)((f64)(w - 1) * D_80055C20) + 1;
                            } else {
                                s2 = 2 - ((w - 0xB) % 3);
                                s0 = (s32)((f64)(w - 0xB) * D_80055C28) + 5;
                            }
                            o = D_80047F38[s0] * 0x7C + s4;
                            ft0 = FP(D_800A1184, o);
                            ft1 = FP(D_800A118C, o);
                            if (ft1 <= ft0) {
                                s1 = 2;
                                if (-ft1 <= ft0) s1 = 1;
                            } else {
                                s1 = 3;
                                if (-ft1 <= ft0) s1 = 0;
                            }
                            func_8002240C(id, s0, s1, s2);
                            func_80013E40(id, s0);
                            p = D_8006A228[id];
                            p += s0;
                            *p = s2;
                            p = D_8006A248[id];
                            p += s0;
                            *p = s1;
                        }
                    }
                }
            }
        }
    }
}
