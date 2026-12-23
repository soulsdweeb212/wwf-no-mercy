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
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E19BC_ovl1 */
void func_800E19BC_ovl1(void *);
#endif
void func_800E2C7C_ovl1(void);
void func_800E30DC_ovl1(void);
void func_800E347C_ovl1(void);
void func_800E3664_ovl1(void);
void func_800E451C_ovl1(void);
void func_800E49FC_ovl1(void);
void func_800E7238_ovl1(void);
void func_80106760_ovl2(void);
#ifdef TARGET_PC
/* PC: the first entries of overlays 3 and 5, which can be loaded at 0x80106760 instead of overlay 2. */
void func_80106760_ovl3(void);
void func_80106760_ovl5(void);
#endif
extern s8 D_80091CB5[];
extern u8 D_80097FD8;
extern s32 D_800F2950;
extern s32 D_80104CD0;
extern s32 D_80104CE8;
#ifdef TARGET_PC
/* PC: overlay 5 writes four s32s from D_801056E0 (its scene's unk4C0, func_80107200_ovl5), so D_801056E0 is one
 * object of 0x10 bytes and D_801056E8 the byte at +8; no code reads that s32 whole (pc_rules 3.8). */
extern s32 D_801056E0[4];
#define D_801056E8 (((u8 *)D_801056E0)[8])
#else
extern u8 D_801056E8;
#endif
extern s32 D_80105814;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801059E0 */
extern u8 D_801059E0[];
#endif
extern s32 D_801059F4;
extern s8 D_80106328[4][16];
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801064B0[4] and D_80106660[4] (one entry for each wrestler); the N64's names of their
 * entries 1 to 3 reach them through the arrays (pc_rules 3.8), and entry 0 is written [0] below. */
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#define D_80106664 D_80106660[1]
#define D_80106668 D_80106660[2]
#define D_8010666C D_80106660[3]
#else
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
extern s32 D_80106660;
extern s32 D_80106664;
extern s32 D_80106668;
extern s32 D_8010666C;
#endif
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

#ifdef TARGET_PC
    /* PC: the two frame records are port.h's FrameRecord; the N64 names the second by its distance, 8 bytes. */
    func_80003044(&D_801059E0[0], &D_801059E0[1]);
#else
    func_80003044(D_801059E0, D_801059E0 + 8);
#endif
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
#ifdef TARGET_PC
    /* PC: 0x80106760 is the first entry of the overlay in slot 2, overlay 2, 3 or 5. The PC calls the loaded one's
     * function by name (pc_rules.md 3.14). */
    s32 loaded = port_loaded_overlay(PORT_SLOT_2);
    switch (loaded) {
    case 2:
        func_80106760_ovl2();
        break;
    case 3:
        func_80106760_ovl3();
        break;
    case 5:
        func_80106760_ovl5();
        break;
    default:
        port_fatal("func_800DA0B0_ovl1: overlay %d in slot 2 has no entry at 0x80106760", loaded);
    }
#else
    func_80106760_ovl2();
#endif
    D_80104CE8 = 0;
#ifdef TARGET_PC /* PC: D_801064B0 is an array of 4: its entry 0 by index */
    D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -1;
#else
    D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
#endif
    D_801066DC = 8;
    D_801056E8 = 0x80;
#ifdef TARGET_PC /* PC: D_80106660 is an array of 4: its entry 0 by index */
    D_80106660[0] = 0;
#else
    D_80106660 = 0;
#endif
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
