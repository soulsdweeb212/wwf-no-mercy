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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011A54 */
s16 func_80011A54(s16);
#endif
void func_80012994(s16, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E609C_ovl1 (void *wrestler, s32 slot) */
s32 func_800E609C_ovl1(Obj *, s32);
#endif
void func_800E6AB8_ovl1(s32);
void func_80117DA8_ovl2(void);
extern s32 D_800F6350;
extern s32 D_800F6364;
extern Obj *D_80106128;

/* func_801104E8_ovl2 - name: updateWrestlerAnims()
 *
 * Runs one frame of the four wrestlers of the opening: steps each one's script (func_800E6AB8_ovl1, repeated while
 * D_800F6350 asks it to catch up), moves them along their paths (func_80117DA8_ovl2), and when a wrestler's wanted
 * animation (+0x2F2) or its frame changed, starts it with func_80012994 after looking up its length with
 * func_80011A54.
 *
 * Worth knowing:
 *   - func_80011A54 cuts its argument to 16 bits itself.
 */
void func_801104E8_ovl2(void) {
    Obj *p;
    s32 i;
    s32 t;

    for (i = 0, p = D_80106128; i < 4; i++, p++) {
        if (D_800F6350 != 0) {
            do {
                D_800F6364 = 0;
                func_800E6AB8_ovl1(i);
            } while (p->unk2FC != 0);
        } else {
            func_800E6AB8_ovl1(i);
        }
    }
    func_80117DA8_ovl2();
    for (i = 0, p = D_80106128; i < 4; i++, p++) {
        if (p->unk266 >= 0 && p->unk2FC == 0) {
            t = func_800E609C_ovl1(p, p->unk2F2);
            if ((t != p->unk2F4 && p->unk2F6 != 0) || p->unk2F8 != p->unk2F6) {
                p->unk2F4 = t;
                p->unk2FA = func_80011A54(t);
                p->unk2F8 = p->unk2F6;
                func_80012994(i, p->unk2F4, p->unk2F6);
            }
        }
    }
}
