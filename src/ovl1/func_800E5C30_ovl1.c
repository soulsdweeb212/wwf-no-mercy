#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    s16 unk26A;
    s16 unk26C;
    s16 unk26E;
    s8 unk270[0x3F];
    s8 unk2AF[0x3F];
    s16 unk2EE;
    s16 unk2F0;
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    s16 unk302;
    s16 unk304;
    s32 unk308;
    u8 pad30C[0xC];
} Ent;

void bcopy(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
Ent *func_800007D4(s32);
#endif
extern s32 D_800F6354[];
extern Ent *D_80106128;

void func_800E5C30_ovl1(void) {
    Ent *p;
    s32 i;
    s32 j;
    s8 *q;

    D_80106128 = func_800007D4(0xC60);
    for (i = 0, p = D_80106128; i < 4; i++, p++) {
        q = p->unk270;
        for (j = 0; j < 0x3F; j++) {
            *q++ = -1;
        }
        p->unk270[0x3C] = 0;
        bcopy(p->unk270, p->unk2AF, 0x3F);
        p->unk264 = p->unk266 = p->unk268 = -1;
        p->unk26A = p->unk26C = p->unk26E = -1;
        p->unk2FE = -1;
        p->unk300 = 0;
        p->unk304 = 0;
        p->unk2F2 = p->unk2F4 = p->unk2F6 = p->unk2F8 = 0;
        p->unk2FC = 0;
        p->unk308 = 0x80;
        p->unk254 = p->unk258 = p->unk25C = 0.0f;
        p->unk260 = 0x800;
        D_800F6354[i] = -1;
    }
}
