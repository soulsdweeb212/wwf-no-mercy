#include "common.h"

typedef struct Ent {
    char pad0[0x78];
    u32 unk78;
    char pad7C[6];
    u16 unk82;
    char pad84[8];
    u16 unk8C;
    char pad8E[0x1C];
    s16 unkAA;
    s16 padAC;
    s16 unkAE;
    char padB0[0xA];
    s16 unkBA;
    s16 padBC;
    s16 unkBE;
    char padC0[0xE];
    s16 unkCE;
    char padD0[0x1E];
    u8 unkEE;
} Ent;
#define AEU(p) ((s16)*(u16 *)&(p)->unkAE)
extern s32 D_80097EC0;
extern s32 D_8016B594;
extern u8 D_80162A80;
extern const f64 D_80150968;
extern const f64 D_80150970;
typedef struct TE { s16 a; s16 b; } TE;
extern TE D_801461E4[];
void func_80111FE0(Ent *, s32 *, s32 *);

s32 func_8011241C(Ent *s0, Ent *a1, s32 sel, s32 r) {
    s32 sp[6];
    s32 i;
    s32 t;
    s32 k;

    switch (sel) {
    case 0:
        r = 0;
        if (s0->unkEE & 4) break;
        if (s0->unk8C & 0x800) s0->unkBE = 0xB4;
        sp[0] = s0->unkBE * 3 + 0xB4;
        sp[1] = (s0->unkAA + s0->unkAE) / 2;
        if (a1->unk8C & 4) sp[2] = (s0->unkCE - 2) * 80;
        else sp[2] = s0->unkCE * 80;
        r = sp[0] - sp[1] - sp[2];
        if ((D_80097EC0 & 0x2000) && (s0->unk82 & 4)) r = r * D_80150968;
        if (s0->unk82 & 2) r = r * D_80150970;
        break;
    case 1:
        i = 0;
        if (s0->unkBE > D_801461E4[0].a) {
            do {
                i++;
            } while (D_801461E4[i].a < s0->unkBE);
        }
        k = 0x5F;
        sp[0] = (s16)(AEU(a1) / 5) + (D_801461E4[i].b + k);
        sp[1] = s0->unkBA * 2;
        sp[2] = (s16)(AEU(s0) / 3) + s0->unkAA / 2;
        func_80111FE0(s0, &sp[4], &sp[5]);
        sp[3] = sp[5] - 0xF;
        if (sp[3] < 0) sp[3] = 0;
        r = sp[0] + sp[1] - sp[2] + sp[3];
        if (r >= 0x5A) {
            if (s0->unkAE >= 0x5A) r = 0x57;
        }
        break;
    case 2: case 9:
        r = 0;
        if (s0->unkEE & 4) break;
        r = 0x64 - (AEU(s0) / 2 + s0->unkAA / 4);
        break;
    case 3:
        r = 0x3C;
        if (!(s0->unkEE & 4)) goto tail300; /* goto kept: as if/else or with the tail repeated, jump2 cross-jumps the andi/bnez too or r = 0x3C lands in the j delay slot */
        break;
    case 4:
        r = 0;
        if (s0->unkEE & 4) break;
        r = 0xB4 - (AEU(s0) / 2 + s0->unkAA / 4);
        if (D_80162A80 & 1) r &= -(D_8016B594 >= 6);
        break;
    case 5:
        r = 0;
        if (s0->unkEE & 4) break;
        t = AEU(a1) / 2 + 200;
        sp[0] = t;
        sp[1] = s0->unkAE / 4 + s0->unkAA;
        r = (sp[0] - sp[1]) / 2;
        break;
    case 6:
        r = 0;
        if (s0->unkEE & 4) break;
    tail300:
        t = AEU(a1) / 2 + 300;
        sp[0] = t;
        sp[1] = s0->unkAE / 4 + s0->unkAA;
        r = (sp[0] - sp[1]) / 2;
        break;
    case 7:
        r = 0;
        if (s0->unkEE & 4) break;
        r = 0x64 - (AEU(s0) / 2 + s0->unkAA / 4);
        if (s0->unk78 & 4) r <<= 3;
        else r <<= 2;
        break;
    case 10:
        r = 0;
        if (s0->unkEE & 4) break;
        r = (0x64 - (AEU(s0) / 2 + s0->unkAA / 4)) << 2;
        break;
    case 8:
        break;
    }
    return (r < 0) ? 0 : r;
}
