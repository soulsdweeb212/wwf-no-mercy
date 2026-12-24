#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Game;

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
} Rule;

extern Game D_800A9478;
#ifdef TARGET_PC /* PC: D_800AA084 is the s32 at +0x34 of D_800AA050 (pc_rules 3.8; as func_800E6824_ovl1) */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif
extern S800A3E48 D_800A3E48;
extern Rule *D_8015B928;
#ifdef TARGET_PC
/* PC: D_80158155, D_80158157, D_80158158 and D_80158159 are bytes 1, 3, 4 and 5 of D_80158154 (port_decls.h;
 * docs/port.md, "Names inside other objects"). */
#define D_80158155 (D_80158154[1])
#define D_80158157 (D_80158154[3])
#define D_80158158 (D_80158154[4])
#define D_80158159 (D_80158154[5])
#else
extern s8 D_80158155;
extern s8 D_80158157;
extern s8 D_80158158;
extern s8 D_80158159;
#endif
void func_800E3664_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_8012E0A8_ovl3(s32);
void func_8012E670_ovl3(s32);
void func_80133DF8_ovl3(void);
void func_80135EE8_ovl3(void);

/* func_8010CC24_ovl3 - name: applyMatchSettings()
 *
 * In game modes 0, 1 and 3 to 6, takes the chosen settings into the match: the kind D_80158155 (or the default of
 * D_8015B928) to func_8012E0A8_ovl3, the pair row D_800AA084 (D_80158158 or D_8015B928's +1; -1 when 7 or more or when
 * the row is taken), and in modes 1 and 3 a count (D_80158159 or D_8015B928's +2, default 4 or 16): in mode 3 the
 * number of slots, 3 to 16; in mode 1 D_800A9478 + 0x114, 4 to 40 (func_8012E670_ovl3). Then func_80135EE8_ovl3.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
void func_8010CC24_ovl3(void) {
    s32 n;

    switch (func_801091F0_ovl3()) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        if (func_801091F0_ovl3() != 3) {
            s32 kind = D_80158155;

            if (kind < 0) {
                kind = D_8015B928->unk0;
            }
            func_8012E0A8_ovl3(kind);
        }
        if (D_80158157 < 0) {
            func_80133DF8_ovl3();
        }
        if (D_80158158 >= -1) {
            D_800AA084 = D_80158158;
        } else {
            D_800AA084 = D_8015B928->unk1;
        }
        if (D_800AA084 >= 7) {
            D_800AA084 = -1;
        }
        if (D_800AA084 >= 0) {
            func_800E3664_ovl1();
            if (D_800A3E48.unk68[D_800AA084].unk32 != 0) {
                D_800AA084 = -1;
            }
        }
        D_80158158 = D_800AA084;
        switch (func_801091F0_ovl3()) {
        case 1:
        case 3:
            if (D_80158159 > 0) {
                n = D_80158159;
            } else if (D_8015B928->unk2 > 0) {
                n = D_8015B928->unk2;
                D_80158159 = n;
            } else {
                n = 4;
                if (func_801091F0_ovl3() == 3) {
                    n = 0x10;
                }
            }
            break;
        }
        switch (func_801091F0_ovl3()) {
        case 3:
            if (n > 0x10) {
                n = 0x10;
            }
            if (n < 3) {
                n = 3;
            }
            D_800A9478.unk112 = n;
            D_800A9478.unk116 = 0;
            D_800A9478.unk118 = 0;
            if (D_800A9478.unk104 & 2) {
                D_800A9478.unk10A = D_800A9478.unk112 * 2;
            } else {
                D_800A9478.unk10A = D_800A9478.unk112;
            }
            break;
        case 1:
            if (n > 0x28) {
                n = 0x28;
            }
            if (n < 4) {
                n = 4;
            }
            D_800A9478.unk114 = n;
            func_8012E670_ovl3(1);
            break;
        }
        break;
    }
    func_80135EE8_ovl3();
}
