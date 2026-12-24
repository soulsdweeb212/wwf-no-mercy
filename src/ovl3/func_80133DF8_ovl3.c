#include "common.h"

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    s16 unk50;
    u8 pad52[0x56 - 0x52];
    u8 unk56;
    u8 pad57[0x5A - 0x57];
    u16 unk5A;
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    u16 unk60;
    u16 unk62;
    void *unk64;
    void *unk68;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0x88 - 0x7C];
} Part;

typedef struct {
    u8 pad0[8];
    u8 unk8[0x20];
} Unk80091CA0;

typedef struct {
    u8 pad0[0x70];
    u8 unk70[12];
} Unk800A9FD4;

typedef struct {
    u8 pad0[5];
    s8 unk5;
} Unk800A945C;

typedef struct {
    u8 pad0[0x24BD];
    s8 unk24BD;
} Unk800A1974;

extern Unk80091CA0 D_80091CA0;
extern Unk800A9FD4 D_800A9FD4;
extern Unk800A945C D_800A945C;
extern Unk800A1974 D_800A1974;
extern u16 *D_80150D0C[];
extern Part *D_80159D0C;
extern s16 D_80159CFC;
extern u16 D_801595B2;
extern s8 D_80158157;
extern s8 D_80158168;
s32 func_801091F0_ovl3(void);
u16 func_80133B34_ovl3(void);
s32 func_80133C44_ovl3(void);
void func_801337A8_ovl3(s32);

/* func_80133DF8_ovl3 - name: openFieldsMenu()
 *
 * Decides from the game mode and D_80158157 whether to load the fields (selectFieldsOfRules) or clear them, copies
 * them to D_80091CA0 + 8, and fills the entries at D_80159D0C from list func_80133B34_ovl3() >> 8 of D_80150D0C
 * (the rest of the 9 get flag 2). Then sets D_80159CFC to 0 and D_80158168 to fieldsMenuAllowed().
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 */
void func_80133DF8_ovl3(void) {
    s32 kind = 0;
    s32 i;
    s32 n;
    s32 row;
    u16 *list;
    Part *p;

    switch (func_801091F0_ovl3()) {
    case 7:
    case 8:
        kind = 1;
        break;
    case 2:
        if (D_801595B2 == 2) {
            kind = 1;
        } else {
            switch (D_80158157) {
            case -1:
                kind = 1;
                break;
            case 0:
                kind = 2;
                break;
            default:
                kind = 0;
                break;
            }
        }
        break;
    default:
        if (D_80158157 < 0) {
            kind = 1;
        }
        break;
    }
    if (kind != 0) {
        if (kind == 1) {
            func_801337A8_ovl3(0);
        } else {
            for (i = 0; i < 12; i++) {
                D_800A9FD4.unk70[i] = 0;
            }
        }
        for (i = 0; i < 12; i++) {
            D_80091CA0.unk8[i] = D_800A9FD4.unk70[i];
        }
        n = func_80133B34_ovl3();
        row = n >> 8;
        n &= 0xFF;
        list = D_80150D0C[row];
        p = D_80159D0C;
        for (i = 0; i < n; i++, list++) {
            p->unk4A &= 0xFFF0;
            p->unk60 = *list;
            p++;
        }
        for (i = n; i < 9; i++, p++) {
            p->unk4A |= 2;
        }
    }
    D_80159CFC = 0;
    D_80158168 = func_80133C44_ovl3();
    if (func_801091F0_ovl3() == 8) {
        D_800A945C.unk5 = 1;
        D_800A1974.unk24BD = -3;
    }
}
