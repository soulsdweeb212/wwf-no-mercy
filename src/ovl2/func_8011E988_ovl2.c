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
    s16 unk302;
    u8 pad304[4];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011A54 */
s16 func_80011A54(s16);
#endif
void func_80012994(s16, s16, s16);
void func_8001A5C4(s16, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80024F84 */
void func_80024F84(s16, s16, s32, s32);
#endif
void func_80025C98(s16, s16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E609C_ovl1 (void *wrestler, s32 slot) */
s32 func_800E609C_ovl1(Obj *, s32);
#endif
void func_800E6AB8_ovl1(s32);
void func_8011E888_ovl2(s32);
void func_8011E91C_ovl2(s32);
extern s8 D_800F6330[];
extern s32 D_800F6364;
extern Obj *D_80106128;
extern u8 D_80106380[][0x2A];
extern s32 D_801064B0[];
extern s32 D_80106660[];
extern s16 D_8015C8F8[];

/* func_8011E988_ovl2 - name: updateWrestlerPose(index)
 *
 * Updates a wrestler's animation like func_801104E8_ovl2 does for all four, and starts his entrance pose
 * (func_80024F84) by his flags.
 */
void func_8011E988_ovl2(s32 arg0) {
    Obj *p = &D_80106128[arg0];
    s32 id = D_801064B0[arg0];
    s32 v = D_80106660[arg0];

    if (id < 0) {
        p->unk308 = 0x80;
    } else {
        p->unk268 = id & 0xFFF;
        p->unk26E = v;
        do {
            D_800F6364 = 0;
            func_800E6AB8_ovl1(arg0);
        } while (p->unk2FC != 0);
        if (id & 0x8000) {
            p->unk2F2 = p->unk2FE = -5;
            p->unk2F6 = 0;
            p->unk308 = 0x80;
        } else {
            func_8011E888_ovl2(arg0);
            func_8011E91C_ovl2(arg0);
            if (p->unk2F2 != p->unk2FE) {
                p->unk2F2 = p->unk2FE;
                p->unk2F6 = 0;
                p->unk302 = p->unk2F4;
            }
            if (p->unk266 >= 0 && p->unk2FC == 0) {
                if (p->unk308 == 0x80) {
                    func_8001A5C4(arg0, D_80106380[arg0]);
                    func_80025C98(arg0, arg0, ((p->unk26A >> 8) & 0x1F) - 1);
                    p->unk2F4 = func_800E609C_ovl1(p, p->unk2F2);
                    p->unk2FA = func_80011A54(p->unk2F4);
                    p->unk2F8 = p->unk2F6 = 0;
                    func_80012994(arg0, p->unk2F4, p->unk2F6);
                    p->unk30C = 1;
                    D_8015C8F8[arg0] = 0;
                } else if (D_8015C8F8[arg0] != 0) {
                    p->unk2F8 = p->unk2F6 = 0;
                    func_80012994(arg0, p->unk2F4, p->unk2F6);
                    D_8015C8F8[arg0] = 0;
                }
                p->unk308 = 4;
            }
        }
    }
    if (p->unk308 != 0x80) {
        if ((p->unk26A & 0xF8) == 0xF8) {
            func_80024F84(arg0, arg0, D_800F6330[p->unk2E8], 0);
        } else {
            func_80024F84(arg0, arg0, ((p->unk26A >> 3) & 0x1F) - 1, 0);
        }
    }
}
