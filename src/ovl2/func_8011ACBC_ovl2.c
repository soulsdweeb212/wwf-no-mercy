#include "common.h"

#ifdef TARGET_PC
/* PC: what a picture of D_8015C908 shows is port_decls.h's ScenePictureInfo. */
typedef ScenePictureInfo Anim;
#else
typedef struct {
    u8 pad0[0xC];
    u16 unkC;
    u16 unkE;
} Anim;
#endif

typedef struct {
    Anim *unk0[4];
    u8 unk10[4];
} Unk80130360;

#ifdef TARGET_PC
/* PC: a row of D_8013046C is port_decls.h's SceneRow, 0x30 bytes, and this file steps from row to row. */
typedef SceneRow Unk8013046C;
#else
typedef struct {
    u8 unk0;
    s8 unk1;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x10];
} Unk8013046C;
#endif

#ifdef TARGET_PC
/* PC: the records of D_8015C908 are port_decls.h's ScenePicture, whose node takes more room on the PC. */
typedef ScenePicture Unk8015C908;
#else
typedef struct {
    u8 pad0[0xDC];
    Anim *unkDC;
    u16 unkE0;
    u16 unkE2;
    s16 unkE4;
    s16 unkE6;
    s8 unkE8;
    u8 unkE9;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
} Unk8015C908;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800225BC */
void func_800225BC(s32, s32, f32);
#endif
void func_800E1FE0_ovl1(s32, s32);
void func_80118094_ovl2(s32);
void func_801181EC_ovl2(s32, Unk8013046C *);
void func_8011A980_ovl2(s32);
void func_8011ABF0_ovl2(s32);
void func_8011B674_ovl2(void);
void func_8011DC30_ovl2(s32);
extern s32 D_800F2958;
extern s32 D_800F295C;
extern s32 D_800F5590;
extern s32 D_800F6350;
extern s32 D_80106470;
extern s32 D_80106614;
extern Unk80130360 *D_80130360[];
extern Unk8013046C D_8013046C[];
extern s32 D_8014B6A0;
extern s16 D_8014B72A;
extern s32 D_8015C8D8;
extern s32 D_8015C904;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8015C908 */
extern Unk8015C908 D_8015C908[4];
#endif
extern s32 D_8015CCF8;
extern s32 D_8015CD10;
extern s32 D_8015CD44;
extern s32 D_8015CD8C;
extern Unk8013046C *D_8016CDB8;

/* func_8011ACBC_ovl2 - name: startScene(scene)
 *
 * Makes scene the current scene of the opening (D_8016CDB8 points at its row of D_8013046C): sets its kind, gives the
 * four scene pictures their info records (+0xDC) from D_80130360 and resets them, sets the fade, music, models and
 * wrestlers it names (func_8011DC30_ovl2, func_80118094_ovl2, func_801181EC_ovl2, func_8011A980_ovl2) and stops the
 * four wrestlers' sounds (func_800225BC).
 */
void func_8011ACBC_ovl2(s32 arg0) {
    Unk8015C908 *p;
    s32 i;

    D_800F295C = 0;
    D_8015CD8C = 0;
    D_8014B6A0 = arg0;
    D_8015C8D8 = 0;
    D_8015CD44 = 0;
    D_8015CD10 = D_8015C904;
    D_8016CDB8 = &D_8013046C[arg0];
    D_8015C904 += D_8016CDB8->unk4 * 2;
    D_8015CCF8 = D_8016CDB8->unk8;
    for (i = 0, p = D_8015C908; i < 4; i++, p++) {
        p->unkDC = D_80130360[D_8015CCF8]->unk0[i];
        p->unkE9 = D_80130360[D_8015CCF8]->unk10[i];
        if (!(D_8016CDB8->unk2 & 0x10)) {
            p->unkEC = 0;
            p->unkE8 = 0;
            p->unkE6 = 0;
            p->unkE4 = 0x100;
            p->unkEE = 0;
            if (p->unkDC != NULL) {
                p->unkE0 = p->unkDC->unkC;
                p->unkE2 = p->unkDC->unkE;
            }
        }
    }
    if (D_8015CCF8 == 1) {
        D_800F295C = 0xFF;
    }
    if (D_8016CDB8->unkA & 0x8000) {
        D_800F295C = 0xFF;
        D_80106614 = 0x3FF;
    } else {
        func_8011ABF0_ovl2(D_8016CDB8->unkA);
    }
    func_8011B674_ovl2();
    D_800F5590 = 0x21;
    if (!(D_8016CDB8->unk2 & 0x80)) {
        func_8011DC30_ovl2(-1);
        func_80118094_ovl2(-1);
    }
    if (D_8016CDB8->unk2 & 0x800) {
        func_801181EC_ovl2(0, &D_8013046C[D_8014B6A0]);
    }
    switch (D_8016CDB8->unk2 & 0x300) {
    case 0x100:
        D_800F295C = 0x80;
        D_800F2958 = 0;
        break;
    case 0x200:
        D_800F295C = 0xA0;
        D_800F2958 = 0;
        break;
    case 0x300:
        D_800F295C = 0x80;
        D_800F2958 = -8;
        break;
    }
    D_80106470 = 0;
    D_800F6350 = (D_8016CDB8->unk2 >> 5) & 1;
    func_8011A980_ovl2(arg0);
    if (D_8016CDB8->unk6 != 0) {
        func_800E1FE0_ovl1(0, D_8016CDB8->unk6);
    }
    func_800225BC(11, 0, 0.0f);
    func_800225BC(11, 1, 0.0f);
    func_800225BC(11, 2, 0.0f);
    func_800225BC(11, 3, 0.0f);
    D_8014B72A = 8;
}
