#include "common.h"

extern u16 D_80048238[];
extern s8 D_80048338[];
extern s8 D_80048340[];
extern s8 D_80048348[];
extern u8 D_80048350[];
#ifdef TARGET_PC
/* PC: D_800484E4 names an address before the object at D_800484F8, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_800484F8[];
#define D_800484E4 ((u8 *)((uptr)D_800484F8 - 0x14))
extern u8 *D_80048500;
#else
extern u8 D_800484E4[];
#endif
extern f64 D_80055C90;
extern f64 D_80055C98;
extern f64 D_80055CA0;
extern f64 D_80055CA8;
extern s32 D_80076280[];
#ifdef TARGET_PC
/* PC: D_80076338 is inside the object at D_80076280. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_80076338 D_80076280[46]
#else
extern s32 D_80076338;
#endif
extern u8 D_8009ED20[];
#ifdef TARGET_PC
/* PC: these names are inside the object at D_800A1130. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1200 ((char *)(D_800A1130 + 0xD0))
#define D_800A1208 ((char *)(D_800A1130 + 0xD8))
#else
extern char D_800A1200[];
extern char D_800A1208[];
#endif
extern s8 D_800A84F0[];
extern s16 D_800A8968;
#ifndef TARGET_PC /* on PC, overlay 4's D_8016B9D0 is read through port_match_man_port (port.h) */
extern s8 D_8016B9D0[];
#endif

s32 func_8000367C(s32, s16, s32, s32, s32);
s16 func_80003734(s32);
void func_8000E670(f32 *, f32 *, f32 *);
s16 func_800147DC(f32, f32);
void func_80017568(s16);
void func_80018480(s8, s8, s8, s8);
u8 func_8001A948(s16);
void func_8001B018(u32);
void func_8001B080(s32);
void func_80027A50(s32, s16);
f32 sqrtf(f32);

/* func_80017780: plays a sound effect for man arg0 (inferred). For effects 0x100 and up it also starts a rumble on the
 * port that man reads (D_8016B9D0, func_80115000), through func_80018480, when D_8009ED20[arg0] is set and the
 * effect has a rumble in the table D_80048350. Overlay 4 calls it from 31 places. */
void func_80017780(s16 arg0, s16 arg1) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    s16 s0;
    s16 s1;
    s16 s2;
    s16 s7;
    s32 v;
    u8 t;

    if (arg1 >= 0x100) {
        arg1 -= 0x100;
        if ((D_8009ED20[arg0] != 0) & ((u16)arg1 < 0x39)) {
            t = D_80048350[arg1];
            if (t != 0) {
#ifdef TARGET_PC
                /* PC: the N64 reads the port that man arg0 reads in the match, the low byte (its fourth byte) of his
                 * 32-bit entry of overlay 4's D_8016B9D0. Overlay 2 can reach this code too, while that address is
                 * overlay 2's own memory: the PC asks for the port only while overlay 4 is loaded, and otherwise
                 * starts no rumble (port.h, port_match_man_port). */
                if (port_loaded_overlay(PORT_SLOT_1) == 4) {
                    s8 port = (s8)port_match_man_port(arg0);
                    func_80018480(port, D_80048348[t], D_80048338[t], D_80048340[t]);
                }
#else
                func_80018480(D_8016B9D0[arg0 * 4 + 3], D_80048348[t], D_80048338[t], D_80048340[t]);
#endif
            }
        }
        if (func_800147DC(*(f32 *)(D_800A1200 + arg0 * 0xB24), *(f32 *)(D_800A1208 + arg0 * 0xB24)) == 0) {
            if ((arg1 == 6) | (arg1 == 0xD)) {
                arg1 = 0;
            } else if ((u16)(arg1 - 0x18) < 6) {
                arg1 = (-(arg1 >= 0x1C) & 9) | 8;
            }
        } else if ((u16)(arg1 - 0x18) < 6) {
            func_8001B018((u16)(arg1 - 0x18));
        }
        if ((u16)(arg1 - 0x45) < 0x14) {
            func_80017568(arg1);
            arg1 = 0;
        }
        if ((u16)arg1 < 0x7F) {
            s1 = D_80048238[arg1];
        } else {
            s1 = -1;
        }
        if ((u16)(arg1 - 0x21) < 2) {
            if (func_80003734(D_80076280[s1]) == 1) {
                s1 = -1;
            }
        }
    } else {
        s1 = arg1;
    }
    if (s1 == 0x2E) {
        if (func_80003734(D_80076338) == 1) {
            s1 = -1;
        }
    }
    if (s1 >= 0xAB) {
        if (func_8001A948(arg0) & 0xFF) {
            s1 = -1;
        }
    }
    if ((s32)((u16)s1 << 16) >= 0) {
        s7 = 0;
        if (D_800A8968 >= 0x14) {
#ifdef TARGET_PC
            /* PC: D_800484F8 has 8 numbers, for 0x14 to 0x1B. For 0x1E the N64 reads the third byte of the address in
             * D_80048500 behind them, which is 0 or 0x8006A270. The PC's address is another one, so it gives the same
             * byte by itself. */
            if (D_800A8968 == 0x1E) {
                s7 = (D_80048500 != NULL) ? (s8)0xA2 : 0;
            } else {
                s7 = (s8)D_800484E4[D_800A8968];
            }
#else
            s7 = (s8)D_800484E4[D_800A8968];
#endif
        }
        if (s1 == 0x15) {
            s2 = 0x80;
        } else {
            func_8000E670(&sp18, &sp1C, &sp20);
            sp18 = sp18 - *(f32 *)(D_800A1200 + arg0 * 0xB24);
            sp20 = sp20 + *(f32 *)(D_800A1208 + arg0 * 0xB24);
            s2 = (s32)((D_80055CA0 - ((sqrtf(sp18 * sp18 + sp20 * sp20) - D_80055C90) * D_80055C98)) * D_80055CA8) + 0x60;
            if (s2 > 0x80) {
                s2 = 0x80;
            }
        }
        if (s1 < 0xB5) {
            if (s1 == 0x21) {
                if (func_8001A948(arg0) & 0xFF) {
                    s1 = 0x23;
                }
            }
            s0 = s1;
            v = func_8000367C(s0, s2, 0x80, 0, -1);
            D_80076280[s0] = v;
            if (s7 != 0) {
                func_80027A50(v, s7);
            }
            if (s0 == 0x20 && D_800A84F0[arg0] < 0x14) {
                s1 = 0xB4;
                if (!(func_8001A948(arg0) & 0xFF)) {
                    s1 = 0xB3;
                }
                s0 = s1;
                D_80076280[s0] = func_8000367C(s0, s2, 0x80, 0, -1);
                if (s7 != 0) {
                    func_80027A50(D_80076280[s0], s7);
                }
            }
        }
        if ((u16)(s1 - 0x26) < 2) {
            func_8001B080(0x14);
        }
    }
}
