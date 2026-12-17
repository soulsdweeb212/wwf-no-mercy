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
    u16 unk26A;
    s16 unk26C;
    s16 unk26E;
    u8 pad270[0x78];
    s8 unk2E8;
    u8 pad2E9[9];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80024F84 */
void func_80024F84(s16, s16, s32, s32);
#endif
void func_8010F5C0_ovl2(s32, s32);
void func_8010FCB4_ovl2(s32);
extern s32 D_80104CD8[];
extern Obj *D_80106128;
extern s32 D_80106438[];

/* func_80110200_ovl2 - name: placeWrestlers(first)
 *
 * For wrestlers first to 3 that have a place in D_80106438: gives each its place and turn (D_80104CD8), starts its
 * walk (func_8010F5C0_ovl2, func_8010FCB4_ovl2) and its animation state (+0x308) (inferred).
 */
void func_80110200_ovl2(s32 arg0) {
    Obj *p = &D_80106128[arg0];

    for (; arg0 < 4; arg0++, p++) {
        if (D_80106438[arg0] >= 0) {
            p->unk268 = D_80106438[arg0];
            p->unk26E = D_80104CD8[arg0];
            p->unk2F2 = -5;
            func_8010F5C0_ovl2(arg0, -10);
            func_8010FCB4_ovl2(arg0);
            if (p->unk266 < 0) {
                p->unk308 = 0x80;
            } else if (p->unk2FC == 0) {
                if (p->unk308 == 0x80) {
                    p->unk2F6 = 0;
                    func_80024F84(arg0, arg0, -1, 0);
                    p->unk30C = 1;
                }
                p->unk308 = 4;
            }
        } else {
            p->unk308 = 0x80;
        }
    }
}
