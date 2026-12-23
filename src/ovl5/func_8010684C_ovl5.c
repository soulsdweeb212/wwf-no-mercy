#include "common.h"

typedef struct {
    char pad0[0x266];
    s16 unk266;
    s16 unk268;
    char pad26A[0x3F];
    s8 unk2A9;
    char pad2AA[0x3E];
    s8 unk2E8;
    char pad2E9[9];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    s16 unk302;
    char pad304[4];
    s32 unk308;
    s16 unk30C;
    char pad30E[0xA];
} Ent318;

void func_800E6AB8_ovl1(s32);
void func_8011D194_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E609C_ovl1 and func_80011A54 */
s16 func_800E609C_ovl1(Ent318 *, s16);
s16 func_80011A54(s16);
#endif
void func_80012994(s16, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80024F84 */
void func_80024F84(s16, s16, s16, s32);
#endif
void func_80025F40(void);
void func_80108494_ovl5(s32);
extern Ent318 *D_80106128;
extern s32 D_800F6350;
extern s32 D_800F6364;
extern s32 D_801470B0;
extern s32 D_801056DC;
extern s32 D_801056E0;
extern s8 D_801470E0[];

void func_8010684C_ovl5(s32 arg0) {
    Ent318 *p = &D_80106128[arg0];

    if (D_800F6350 != 0) {
        while (TRUE) {
            D_800F6364 = 0;
            func_800E6AB8_ovl1(arg0);
            if (p->unk2FC == 0) {
                break;
            }
        }
    } else {
        func_800E6AB8_ovl1(arg0);
    }
    if (arg0 == 0) {
        if (D_801470B0 != 0) {
            func_8011D194_ovl5();
            D_801470B0 = 0;
        } else if (p->unk2FC == 1) {
            D_801470B0 = 1;
        }
    }
    if ((D_801056DC & 2) && D_801056E0 != -0x13) {
        switch (D_801470E0[p->unk2E8]) {
        case 0:
            p->unk2FE = 0x3089;
            break;
        case 1:
            p->unk2FE = 0x3073;
            break;
        case 2:
            p->unk2FE = 0x306C;
            break;
        case 3:
            p->unk2FE = 0x307A;
            break;
        case 4:
            p->unk2FE = 0x446C;
            break;
        case 5:
            p->unk2FE = 0x446E;
            break;
        case 6:
            p->unk2FE = 0x446B;
            break;
        case 7:
            p->unk2FE = 0x3202;
            break;
        }
        p->unk300 = 0;
    } else if (D_801056E0 != -0x10 && !(D_801056DC & 2) && p->unk2FE != 0x3089) {
        p->unk2FE = 0x3089;
        p->unk300 = 0;
        p->unk2F6 = 0;
    }
    if (p->unk2F2 != p->unk2FE) {
        p->unk2F2 = p->unk2FE;
        p->unk2F6 = 0;
        p->unk302 = p->unk2F4;
    }
    if (p->unk268 < 0 || p->unk266 < 0) {
        p->unk308 = 0x80;
    } else if (p->unk2FC == 0) {
        if (p->unk308 == 0x80) {
            p->unk2F4 = func_800E609C_ovl1(p, p->unk2F2);
            p->unk2FA = func_80011A54(p->unk2F4);
            p->unk2F6 = 0;
            p->unk2F8 = 0;
            func_80012994(arg0, p->unk2F4, p->unk2F6);
            p->unk30C = 1;
        }
        func_80108494_ovl5(arg0);
    }
    if (D_801056DC & 2) {
        func_80024F84(arg0, arg0, p->unk2A9 - 1, 0);
        func_80025F40();
    } else {
        func_80024F84(arg0, arg0, -1, 0);
    }
}
