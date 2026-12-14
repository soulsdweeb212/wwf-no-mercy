#include "common.h"

typedef struct SE {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x6E];
    u16 unk8A;
    char pad8C[0x16];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0x24];
    s16 unkCC;
    char padCE[0x2E];
    char unkFC[0x10];
    s32 unk10C;
    char pad110[0x10];
    f32 unk120;
    char pad124[4];
    f32 unk128;
    char pad12C[0x15C];
    f32 unk288;
    f32 unk28C;
    f32 unk290;
    char pad294[4];
    s32 unk298;
    char pad29C[0x50];
    u8 unk2EC;
} SE;
typedef struct SO {
    char pad0[0x2C];
    SLOT_OF(SE) unk2C;
} SO;
extern s32 D_8014D1D8[];
extern f64 D_80150C50;
extern f64 D_80150C58;
extern f64 D_80150C60;
extern f64 D_80150C68;
s32 func_8012EC28(void *);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
s32 func_8012E13C(s32, s32);
void func_8012F848(SE *, s32, s32);
void func_8012C928(SE *, f32, s32, s32);
void func_8012FFF0(SE *);
void func_80131BD0(SE *, void *);
#endif
void func_8012F660(SO *, s32);

void func_8011F590(SO *a) {
    SE *e;
#ifdef TARGET_PC
    /* PC: case 1 sets n and d only for some values of unkA6; the N64 reads what their registers hold for the others. */
    s32 n = 0;
    s32 d = 0;
#else
    s32 n;
    s32 d;
#endif
    s32 v;

    e = SLOT_PTR(SE, a->unk2C);
    switch (e->unk18) {
    case 0:
        SLOT_PTR(SE, a->unk2C)->unkCC = func_8012EC28(e->unkFC);
        d = func_8012E294(SLOT_PTR(SE, a->unk2C)->unk10C, D_8014D1D8[SLOT_PTR(SE, a->unk2C)->unkCC]);
        if (SLOT_PTR(SE, a->unk2C)->unk8A & 1) {
            n = (d < 1) ? 0x2F6A : 0x2F68;
        } else {
            n = 0x2F67;
            if (d > 0) {
                n = 0x2F69;
            }
        }
        func_8012F848(SLOT_PTR(SE, a->unk2C), n, 6);
        SLOT_PTR(SE, a->unk2C)->unk18++;
        break;
    case 1:
        func_8012C928(e, 2.0f, 0, 0xFFFFE);
        if (SLOT_PTR(SE, a->unk2C)->unkA2 > 0) {
            return;
        }
        if (!(SLOT_PTR(SE, a->unk2C)->unk8A & 1)) {
            SLOT_PTR(SE, a->unk2C)->unk10C = func_8012E13C(SLOT_PTR(SE, a->unk2C)->unk10C, 0x800);
        }
        func_8012FFF0(SLOT_PTR(SE, a->unk2C));
        if (SLOT_PTR(SE, a->unk2C)->unkA6 >= 0x2F67) {
            if (SLOT_PTR(SE, a->unk2C)->unkA6 < 0x2F69) {
                n = 0x2F6B;
                v = SLOT_PTR(SE, a->unk2C)->unkCC + 1;
                do {
                    d = D_8014D1D8[v & 3];
                } while (0);
            } else if (SLOT_PTR(SE, a->unk2C)->unkA6 < 0x2F6B) {
                n = 0x2F6C;
                v = SLOT_PTR(SE, a->unk2C)->unkCC - 1;
                do {
                    d = D_8014D1D8[v & 3];
                } while (0);
            }
        }
        func_8012F848(SLOT_PTR(SE, a->unk2C), n, 1);
        n = SLOT_PTR(SE, a->unk2C)->unk2EC;
        SLOT_PTR(SE, a->unk2C)->unk298 = func_8012E294(d, SLOT_PTR(SE, a->unk2C)->unk10C) / n;
        switch (SLOT_PTR(SE, a->unk2C)->unkCC) {
        case 0:
            SLOT_PTR(SE, a->unk2C)->unk288 = 0;
            SLOT_PTR(SE, a->unk2C)->unk290 = (D_80150C50 - SLOT_PTR(SE, a->unk2C)->unk128) / n;
            break;
        case 1:
            SLOT_PTR(SE, a->unk2C)->unk288 = (D_80150C58 - SLOT_PTR(SE, a->unk2C)->unk120) / n;
            SLOT_PTR(SE, a->unk2C)->unk290 = 0;
            break;
        case 2:
            SLOT_PTR(SE, a->unk2C)->unk288 = 0;
            SLOT_PTR(SE, a->unk2C)->unk290 = (D_80150C60 - SLOT_PTR(SE, a->unk2C)->unk128) / n;
            break;
        case 3:
            SLOT_PTR(SE, a->unk2C)->unk288 = (D_80150C68 - SLOT_PTR(SE, a->unk2C)->unk120) / n;
            SLOT_PTR(SE, a->unk2C)->unk290 = 0;
            break;
        }
        SLOT_PTR(SE, a->unk2C)->unk28C = 0;
        SLOT_PTR(SE, a->unk2C)->unk18++;
        break;
    case 2:
        SLOT_PTR(SE, a->unk2C)->unk10C = func_8012E13C(e->unk10C, e->unk298);
        func_80131BD0(SLOT_PTR(SE, a->unk2C), &SLOT_PTR(SE, a->unk2C)->unk288);
        func_8012C928(SLOT_PTR(SE, a->unk2C), 2.0f, 0, 0xFFFFE);
        if (SLOT_PTR(SE, a->unk2C)->unkA2 > 0) {
            return;
        }
        func_8012F848(SLOT_PTR(SE, a->unk2C), SLOT_PTR(SE, a->unk2C)->unkA6 + 2, 1);
        SLOT_PTR(SE, a->unk2C)->unk18++;
        break;
    case 3:
        func_8012F660(a, 0x200);
        break;
    }
}
