#include "common.h"

#ifdef TARGET_PC
/* PC: a row of D_8013046C is port_decls.h's SceneRow, 0x30 bytes, and this file steps from row to row. */
typedef SceneRow Unk8013046C;
#else
typedef struct {
    u8 unk0;
    u8 pad1[9];
    s16 unkA;
    u8 padC[0x10];
} Unk8013046C;
#endif

void func_80017C64(s32, s32, s32);
void func_8010DD38_ovl2(s32);
void func_801181EC_ovl2(s32, Unk8013046C *);
void func_8011A428_ovl2(void);
s32 func_8011A8A4_ovl2(s32);
void func_8011A918_ovl2(s32);
void func_8011ABF0_ovl2(s32);
void func_8011ACBC_ovl2(s32);
extern s32 D_800A10B0;
extern s32 D_801056E0;
extern s32 D_80106614;
extern Unk8013046C D_8013046C[];
extern s32 D_8014B6A0;
extern s32 D_8014B6A4;
extern s32 D_8014B6A8;
extern s32 D_8014B6AC;
extern s16 D_8014B728;
extern s32 D_8015CCC8;
extern Unk8013046C *D_8016CDB8;

/* func_8011AFE8_ovl2 - name: stepScene(still)
 *
 * One step of the opening's scene: starts the scene D_8014B6A0 when it changed (startScene, func_8011ACBC_ovl2),
 * else follows the row's +0x0A, then the wrestlers' scripts of the scene D_8014B6A8 (func_8011A918_ovl2) and its
 * music (func_801181EC_ovl2); with still 0 it also updates the scene (func_8011A428_ovl2) and moves by D_8014B728.
 */
void func_8011AFE8_ovl2(s32 arg0) {
    s32 a;
    s32 b;

    if (D_8014B6A4 != D_8014B6A0) {
        D_8014B6A4 = D_8014B6A8 = D_8014B6A0;
        func_8011ACBC_ovl2(D_8014B6A0);
    } else if (D_8014B6AC != D_8016CDB8->unkA) {
        func_8011ABF0_ovl2(D_8016CDB8->unkA);
    } else {
        func_8010DD38_ovl2(D_8014B6AC & 0x8000);
    }
    if (D_8014B6A8 != D_8014B6A0) {
        func_8011A918_ovl2(D_8014B6A8);
        func_801181EC_ovl2(0, &D_8013046C[D_8014B6A8]);
    }
    D_801056E0 = -6;
    if (arg0 == 0) {
        func_8011A428_ovl2();
        switch (D_8014B728) {
        case 1:
            a = 0xC;
            b = 1;
            break;
        case 2:
            a = 0xD;
            b = 1;
            break;
        default:
            a = 0;
            b = 1;
            break;
        case -2:
            a = 0;
            b = 0x3C;
            break;
        case -1:
            a = 0xB;
            b = 1;
            break;
        }
        func_80017C64(a, b, 0x50);
        if (D_800A10B0 & 4) {
            D_80106614 = 0x1FF;
        } else if (D_8016CDB8->unkA & 0x8000) {
            D_80106614 = 0x3FF;
        } else {
            D_80106614 = 0;
        }
        D_8015CCC8 = func_8011A8A4_ovl2(D_8015CCC8);
    }
}
