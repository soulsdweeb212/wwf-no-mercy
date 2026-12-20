#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

void func_8000A470(s32);
void func_80017C64(s32, s32, s32);
void func_8002173C(s32);
void func_800DF694_ovl1(void);
void func_80106944_ovl2(void);
void func_801075DC_ovl2(Gfx **, s32, s32);
void func_80107964_ovl2(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011AFE8_ovl2 with the parameter of its definition */
void func_8011AFE8_ovl2(void);
#endif
extern s32 D_800457A0;
extern s32 D_800A10B0;
extern s32 D_800A872C;
extern u8 D_800BD5A0;
extern s32 D_800F295C;
extern s32 D_801056D0;
#ifdef TARGET_PC
/* PC: D_8010663E is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663E D_80106638.pressed
#else
extern u16 D_8010663E;
#endif
extern s32 D_8015C8E4;
extern s32 D_8015CCF0;
extern s32 D_8015CD04;
extern Gfx *D_8015CD38;
extern Gfx D_8015CDA0[2][0x1000];

/* func_80106AB0_ovl2 - name: openingFrame()
 *
 * One frame of overlay 2: swaps the two display-list buffers (D_8015CDA0), runs the screen whose number is in
 * D_800A872C (func_80106944_ovl2), fades the screen in or out by D_801056D0 when D_800457A0 asks for it, and builds the
 * frame's display lists (func_801075DC_ovl2, func_80107964_ovl2). Returns -1 when the screen is over (it then sets the
 * next mode in D_800A10B0), else 0.
 *
 * Worth knowing:
 *   - On the title and attract screens (0, 0x51, 0x62) it calls func_8011AFE8_ovl2 without an argument; that function
 *     reads a0, which still holds the screen number from the test before the call.
 */
s32 func_80106AB0_ovl2(void) {
    s32 v;
    s32 n;

    D_8015CD04 ^= 1;
    D_8015CD38 = D_8015CDA0[D_8015CD04];
    {
        Gfx *_g = D_8015CD38++;

        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    switch (D_800A872C) {
    case 0x1:
        func_8000A470(D_800BD5A0);
        break;
    case 0x5:
    case 0xB:
    case 0x11:
    case 0x17:
        func_8002173C(1);
        break;
    default:
        func_8002173C(0);
        break;
    }
    func_80106944_ovl2();
    if (D_800A10B0 == 0x18) {
        if (D_800A872C == 0) {
            D_800457A0 = -1;
        }
    } else if (!(D_800A10B0 & 0x30)) {
        if (D_800A872C == 0 || D_800A872C == 0x51 || D_800A872C == 0x62) {
#ifdef TARGET_PC
            /* PC: the N64 call passes no argument, but func_8011AFE8_ovl2 reads a0, which still holds D_800A872C: the
             * test above loaded it there, and nothing writes a0 before the jal on either path. The PC passes it. */
            func_8011AFE8_ovl2(D_800A872C);
#else
            func_8011AFE8_ovl2();
#endif
            if (D_800A872C == 0 && D_8015C8E4 != 0 && (D_8010663E & 0x9000)) {
                D_800457A0 = 1;
            }
        }
    }
    if (D_800457A0 > 0) {
        v = D_801056D0;
        if (v >= 0) {
            D_801056D0 = v + 0x10;
            if (D_801056D0 >= 0xFF) {
                D_801056D0 = 0xFF;
                if (v >= 0xFF) {
                    D_800457A0 = -1;
                }
                D_800F295C = 0;
            }
        } else {
            D_801056D0 = v - 0x10;
            if (D_801056D0 < -0xFE) {
                D_801056D0 = -0xFF;
                if (v >= -0xFF) {
                    D_800457A0 = -1;
                }
                D_800F295C = 0;
            }
        }
        if (D_800457A0 < 0) {
            func_80017C64(0, 1, 0x50);
        }
    } else if (D_8015CCF0 == 0 && D_800A872C == 0 && D_8015C8E4 == 0) {
        if (D_801056D0 > 0) {
            D_801056D0 -= 0x20;
            if (D_801056D0 < 0) {
                D_801056D0 = 0;
            }
        } else {
            D_801056D0 += 0x10;
            if (D_801056D0 > 0) {
                D_801056D0 = 0;
            }
        }
    }
    func_801075DC_ovl2(&D_8015CD38, D_801056D0, (D_800A872C - 2) / 6);
    func_80107964_ovl2(&D_8015CD38);
    if (D_800457A0 < 0) {
        D_800F295C = 0;
        /* gotos kept: repeating the store and return at each site makes jump2 keep the last copy (0xA) instead of case -3; a plain return -1 after the store changes the delay slots */
        if (D_800A10B0 & 0x20) {
            switch (D_800457A0) {
            case -8:
                n = 2;
                goto set;
            case -3:
                n = 0xE;
            set:
                D_800A10B0 = n;
                goto done;
            case -4:
                n = 0x2A;
                goto set;
            }
        } else if (D_800A10B0 & 0x10) {
            if (D_800A10B0 != 0x18) {
                n = 0x18;
                goto set;
            }
        } else if (D_800A10B0 & 4) {
            n = 0xA;
            goto set;
        }
        D_800A10B0 = 0;
    done:
        return -1;
    }
    func_800DF694_ovl1();
    return 0;
}
