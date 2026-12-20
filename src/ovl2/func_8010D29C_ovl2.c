#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Cmd;

typedef struct {
    s32 unk0;
    u8 pad4[0xE];
    u8 unk12;
    u8 pad13[5];
    s32 unk18;
    s32 unk1C;
    u8 pad20[0xC];
    u16 unk2C[8];
    u8 unk3C[0x1C];
} S80097EC0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_800E1D7C_ovl1(void);
void func_800EBE0C_ovl1(s32, s32);
void func_8010C998_ovl2(s32);
void func_8010CE80_ovl2(void);
void func_8010CE9C_ovl2(s32, s32);
void func_8010CFA8_ovl2(s32, s32);
s32 func_8010D1E0_ovl2(Cmd *);
void func_8010DC70_ovl2(s32);
void func_8011D2F8_ovl2(s32, s32, s32);
extern S80097EC0 D_80097EC0;
extern s32 D_800A9418;
extern s32 D_800A9950;
extern u8 D_800BD5A0;
extern u16 D_800BD900[];
extern s32 D_801056A8[];
extern s32 D_801056D0;
extern s32 D_80106138;
extern s32 D_80106450[];
extern s32 D_80106620[];
extern s16 D_80106682;
extern s32 D_80106688[];
extern s16 D_801066D8;
extern s16 D_801066E0;
#ifndef TARGET_PC /* on PC, D_8012588E is the field unk2 of the rows of D_8012588C (port_decls.h's WrestlerAction) */
extern u16 D_8012588E[];
#endif
extern Cmd D_80125CF8[];
extern s16 D_80133C42;
extern s16 D_80133C44;
extern s16 D_80133C46;
extern u16 D_80133C48;
extern s32 D_80133C60;
extern s32 D_80133C68;
extern s32 D_80133C74;
extern s32 D_80133C78;
extern s32 D_80133C7C;
extern s16 D_80133C80;
extern s16 D_80133C88;
extern s16 D_80133C8A;
extern s16 D_80133C8C;
extern s16 D_8015C8E0;
extern s16 D_8015C8F8[];
extern s16 D_8015CCCC[];
extern s16 D_8015CD90[];

/* func_8010D29C_ovl2 - name: startSceneStep(step)
 *
 * Starts step step of the scripted screens 0x29 to 0x2E (inferred): reads the command D_80125CF8[step] and sets the
 * scene's state, the wrestlers and the sounds by it (func_800173C0).
 */
s32 func_8010D29C_ovl2(s32 arg0) {
    Cmd *p = &D_80125CF8[arg0];
    s32 n;
    s32 b;
    s32 t;
    s32 r;
    u32 c;
    s32 m;
    s32 v;

    D_80133C8A = -1;
    D_80133C7C = 4;
    D_80133C80 = 0;
    D_801066E0 = 0;
    D_800A9418 = 0;
    D_80133C8C = 0;
    D_80133C74 = 0;
    D_80133C78 = 0x10;
    for (;; p++, arg0++) {
        n = p->unk0 & 0xF;
        b = p->unk1;
        switch (p->unk0 & 0xF0) {
        case 0x10:
            D_800A9950 = 0x200000;
            D_80097EC0.unk0 = 0;
            switch (n) {
            case 6:
                t = D_800BD5A0 + 6;
                break;
            case 8:
                D_80097EC0.unk0 = 0x10000;
            case 7:
                t = D_800BD5A0 + 0x10;
                break;
            default:
                t = n;
                break;
            }
            D_80133C48 = 0;
            switch (p->unk2) {
            case 1:
                D_801056D0 = 0xFF;
                break;
            case 0:
                D_80133C78 = 0x40;
            case 2:
                D_801056D0 = -0xFF;
                break;
            case 3:
                func_8010CE80_ovl2();
                break;
            }
            func_8010DC70_ovl2(t);
            break;
        case 0x60:
            func_800E1D7C_ovl1();
            D_80133C68 = 0;
            v = p->unk2;
            D_80133C68 = n;
            D_80106138 = 0;
            D_80133C60 = v;
            break;
        case 0x20:
            D_80133C48 |= 1 << n;
#ifdef TARGET_PC
            /* PC: the N64 reads the command's byte at +0x03, the second byte of the 16-bit unk2: its low 8 bits. */
            D_8015CCCC[n] = p->unk2 & 0xFF;
#else
            D_8015CCCC[n] = ((u8 *)p)[3];
#endif
            D_80106688[n] = p->unk2 >> 8;
            D_80106450[n] = 0;
            D_80106620[n] = 0;
            D_801056A8[n] = 0;
            D_8015CD90[n] = 1;
            D_8015C8F8[n] = 1;
#ifdef TARGET_PC
            /* PC: the N64 steps two u16 a row from D_8012588E, the field +0x02 of row 0 of D_8012588C: the PC reads
             * that row's unk2. */
            t = D_8012588C[D_8015CCCC[n]].unk2;
#else
            t = D_8012588E[D_8015CCCC[n] * 2];
#endif
            if (t & 0x700) {
                func_8010CFA8_ovl2(n, t);
            } else {
                func_8010CE9C_ovl2(n, D_80106688[n]);
                if (t & 0x800) {
                    D_801056A8[n] = 1;
                    if (p[1].unk0 == p->unk0 && ((c = p[1].unk2) & 0xFF) == D_8015CCCC[n]) {
                        p++;
                        D_80106620[n] = (c >> 8) - D_80106688[n];
                        arg0++;
                        b = p->unk1;
                    } else {
                        D_80106620[n] = 1;
                    }
                    func_8010CE9C_ovl2(n + 4, D_80106688[n] + D_801056A8[n]);
                }
            }
            break;
        case 0x30:
            D_80106682 = n;
            D_801066D8 = 0;
            D_80133C80 = p->unk2;
            break;
        case 0x40:
            D_80106682 = n | 0x80;
            D_801066D8 = 0;
            D_80133C46 = 0;
            D_80133C80 = p->unk2;
            b = 0xFF;
            break;
        case 0x50:
            D_80133C8A = n;
            switch (n) {
            case 0:
                D_801056D0 = 0xFF;
                D_80133C78 = 0x30;
                func_800173C0(0x15);
                b = 0;
                break;
            case 1:
                func_800173C0(0x4A);
                b = 0;
                break;
            case 2:
                func_800173C0(0x49);
                b = 0;
                break;
            case 7:
                D_80133C88 = 7;
                b = 0;
                break;
            case 8:
                D_80133C88 = 0;
                b = 0;
                break;
            case 4:
                D_80133C88 = 0x37;
                func_8010C998_ovl2(0x20);
                break;
            case 5:
                func_8011D2F8_ovl2(D_8015C8E0, 0, 8);
                break;
            case 6:
                func_8011D2F8_ovl2(D_8015C8E0, 0, 5);
                D_80133C7C = 8;
                break;
            case 10:
                func_8011D2F8_ovl2(D_8015C8E0, 0, 0xA);
                break;
            case 9:
                D_80133C88 = 0;
                break;
            case 3:
                break;
            }
            break;
        case 0x70:
            if (func_8010D1E0_ovl2(p) != 0) {
                p += b;
                arg0 += b;
            }
            b = 0;
            break;
        case 0x80:
            if ((p->unk2 & 0xF) == 0xF) {
                func_800EBE0C_ovl1(0, 0);
            } else {
                func_800EBE0C_ovl1(D_800BD900[p->unk2 & 7], D_800BD900[(p->unk2 >> 4) & 7]);
            }
            b = 0;
            break;
        case 0x90:
            D_80097EC0.unk2C[n] = D_800BD900[p->unk2] & 0xFFF;
            D_80097EC0.unk3C[n] = (D_800BD900[p->unk2] >> 12) & 3;
            b = 0;
            break;
        case 0xA0:
            if (p->unk2 & 0x8000) {
                t = D_80097EC0.unk18 + (p->unk2 - 0x10000);
            } else {
                t = D_80097EC0.unk18 + p->unk2;
            }
            D_80097EC0.unk1C = -1;
            if (t >= 0) {
                D_801066D8 = t;
            } else {
                D_801066D8 = 0;
            }
            b = -1;
            break;
        default:
            if (D_80133C46 < 0) {
                D_80133C74 = 0xFF;
                D_801056D0 = 0xFF;
            }
            return 0;
        }
        if (D_80133C46 == 0 && b != 0) {
            break;
        }
    }
    D_80133C44 = p->unk0;
    if (b == 0xFF) {
        r = -1;
    } else {
        r = p->unk1;
    }
    D_80133C42 = r;
    return arg0 + 1;
}
