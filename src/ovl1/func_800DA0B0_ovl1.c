#include "common.h"

void func_80001340(s32);
void func_80003044(void *, void *);
void func_80003094(void);
void func_80003944(s32);
void func_80005BD8(s32);
void func_8000A4DC(s32);
void func_8000B280(void);
void func_800DA494_ovl1(void);
void func_800DD1EC_ovl1(void);
void func_800DEAAC_ovl1(void);
void func_800DF1F0_ovl1(void);
void func_800E19BC_ovl1(void *);
void func_800E2C7C_ovl1(void);
void func_800E30DC_ovl1(void);
void func_800E347C_ovl1(void);
void func_800E3664_ovl1(void);
void func_800E451C_ovl1(void);
void func_800E49FC_ovl1(void);
void func_800E7238_ovl1(void);
void func_80106760_ovl2(void);
extern s8 D_80091CB5[];
extern u8 D_80097FD8;
extern s32 D_800F2950;
extern s32 D_80104CD0;
extern s32 D_80104CE8;
extern u8 D_801056E8;
extern s32 D_80105814;
extern u8 D_801059E0[];
extern s32 D_801059F4;
extern s8 D_80106328[4][16];
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
extern s32 D_80106660;
extern s32 D_80106664;
extern s32 D_80106668;
extern s32 D_8010666C;
extern s8 D_80106680;
extern s32 D_801066DC;

/* func_800DA0B0_ovl1 - name: frontEndInit()
 *
 * Starts the front end: sets up the frame records, the heap's blocks, the cache (func_800DF1F0_ovl1), the save data's
 * tables, both cameras (func_800E19BC_ovl1), the scene (func_800DEAAC_ovl1, not in mode 2), the pages
 * (func_800DD1EC_ovl1), and calls the first entry of the overlay in the second slot (0x80106760: overlay 2, 3 or 5).
 *
 * Terms:
 *   mode   D_80097FD8, which the overlays test (2 skips the scene; inferred: a mode without the 3D background).
 */
void func_800DA0B0_ovl1(void) {
    s32 i;
    s32 j;
    s8 *p;
    s32 v;

    func_80003044(D_801059E0, D_801059E0 + 8);
    func_80003094();
    func_80001340(0x1E0);
    func_80005BD8(0xF);
    func_8000B280();
    func_800E7238_ovl1();
    func_800DF1F0_ovl1();
    func_8000A4DC(1);
    func_800E49FC_ovl1();
    func_800E347C_ovl1();
    func_800E30DC_ovl1();
    func_800E3664_ovl1();
    func_800E2C7C_ovl1();
    func_800E451C_ovl1();
    func_800E19BC_ovl1(D_801059E0);
    if (D_80097FD8 != 2) {
        func_800DEAAC_ovl1();
    }
    func_800DD1EC_ovl1();
    func_80106760_ovl2();
    D_80104CE8 = 0;
    D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
    D_801066DC = 8;
    D_801056E8 = 0x80;
    D_80106660 = 0;
    D_80106664 = 0;
    D_80106668 = 0;
    D_8010666C = 0;
    D_80105814 = 0;
    D_80104CD0 = 0;
    D_80106680 = 0x40;
    D_801059F4 = -1;
    for (i = 0; i < 4; i++) {
        for (j = 0xF; j >= 0; j--) {
            D_80106328[i][j] = 0;
        }
    }
    D_800F2950 = 0;
    func_800DA494_ovl1();
    v = -1;
    j = 3;
    p = &D_80091CB5[3];
    do {
        *p = v;
        j--;
        p--;
    } while (j >= 0);
    func_80003944(0x7F);
}
