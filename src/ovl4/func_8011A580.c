#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    char pad0[0x34];
    s32 unk34;
} Looks;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[6];
    u16 unk82;
    char pad84[2];
    u16 unk86;
    char pad88[2];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    char padA4[0x28];
    s16 unkCC;
    char padCE[0x20];
    u8 unkEE;
    char padEF;
    u8 unkF0;
    char padF1[0xB];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x16C];
    s32 unk298;
    char pad29C[0x3C];
    f32 unk2D8;
    char pad2DC[8];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[4];
    u8 unk2EC;
    char pad2ED[0x6B];
} Man;                                  /* 0x358 */
typedef struct {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern Vec3 D_8014D1A8[];
extern s32 D_8014D238[];

void func_800EB77C(Man *, s32, Man *, s32);
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011B168 */
s32 func_8011B168(Task *);
#endif
s32 func_8011B320(Task *, s32);
void func_8011B524(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Man *, Man *, Man *);
#endif
void func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 and func_8012E13C */
void func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74, func_8012EA9C and func_8012ECA0 */
f32 func_8012EA74(Vec3 *, Vec3 *);
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848, func_80131BD0 and func_80134420 */
void func_8012F848(Man *, s32, s32);
void func_80131BD0(Man *, Vec3 *);
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);

void func_8011A580(Task *arg0) {
    Vec3 off;
    Vec3 pos;
    Vec3 speed;
    s32 dir;
    s32 target;
    s32 angle;
    s32 frames;
    s32 anim;

    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        SLOT_PTR(Man, arg0->unk2C)->unkF0 &= ~4;
        SLOT_PTR(Man, arg0->unk2C)->unk8A &= ~2;
        SLOT_PTR(Man, arg0->unk30)->unk8A &= ~2;
        if (!(SLOT_PTR(Looks, SLOT_PTR(Man, arg0->unk2C)->unk2E4)->unk34 & 0x2000)) {
            SLOT_PTR(Man, arg0->unk2C)->unk78 |= 0x1000000;
        }
        if (!(SLOT_PTR(Looks, SLOT_PTR(Man, arg0->unk30)->unk2E4)->unk34 & 0x2000)) {
            SLOT_PTR(Man, arg0->unk2C)->unk78 |= 0x2000000;
        }
        if ((SLOT_PTR(Man, arg0->unk2C)->unk78 & 1) && !(SLOT_PTR(Man, arg0->unk30)->unkEE & 4)) {
            SLOT_PTR(Man, arg0->unk2C)->unk78 &= ~0x2000000;
        }
        SLOT_PTR(Man, arg0->unk30)->unk86 = 0x21;
        if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 4) {
            SLOT_PTR(Man, arg0->unk30)->unk86 |= 0x40;
        }
        SLOT_PTR(Man, arg0->unk2C)->unk2D8 = func_8012EA74(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &SLOT_PTR(Man, arg0->unk30)->unkFC);
        func_8012F848(SLOT_PTR(Man, arg0->unk2C), (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100) ? 0x2ED7 : 0x2ECD, 2);
        dir = func_8011B168(arg0);
        if (func_8011B320(arg0, dir)) {
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 4;
            break;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x2000000) {
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100) ? 0x2ED9 : 0x2ED5, 2);
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 7;
            break;
        }
        if ((dir & 1) && (SLOT_PTR(Man, arg0->unk2C)->unk82 & 1)) {
            SLOT_PTR(Man, arg0->unk30)->unk86 &= ~1;
            SLOT_PTR(Man, arg0->unk30)->unk86 |= 8;
        } else if ((SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x10000000) && !(SLOT_PTR(Man, arg0->unk30)->unk86 & 8)) {
            SLOT_PTR(Man, arg0->unk2C)->unkCC = dir / 2;
            func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0xC2, SLOT_PTR(Man, arg0->unk30), 0xC3);
            break;
        } else {
            target = D_8014D238[dir];
#ifdef TARGET_PC
            /* PC: the N64's statement; unk2C holds the handle of the record. */
            Man *man = SLOT_PTR(Man, arg0->unk2C);
            man->unk298 = func_8012E294(target, func_8012E13C(man->unk10C, 0x800)) / man->unk2EC;
#else
            arg0->unk2C->unk298 = func_8012E294(target, func_8012E13C(arg0->unk2C->unk10C, 0x800)) / arg0->unk2C->unk2EC;
#endif
        }
        SLOT_PTR(Man, arg0->unk30)->unkCC = dir / 2;
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        break;
    case 1:
        if (!(SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x1000000)) {
            if (SLOT_PTR(Man, arg0->unk30)->unk86 & 8) {
                angle = func_8012EA9C(&SLOT_PTR(Man, arg0->unk30)->unk120, &D_8014D1A8[SLOT_PTR(Man, arg0->unk30)->unkCC]);
                angle = func_8012E294(angle, SLOT_PTR(Man, arg0->unk30)->unk10C);
                frames = SLOT_PTR(Man, arg0->unk2C)->unkA2;
                if (frames == 0) {
                    frames = 1;
                }
                SLOT_PTR(Man, arg0->unk2C)->unk298 = angle / frames;
            }
            SLOT_PTR(Man, arg0->unk2C)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk2C)->unk10C, SLOT_PTR(Man, arg0->unk2C)->unk298);
            SLOT_PTR(Man, arg0->unk30)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk30)->unk10C, SLOT_PTR(Man, arg0->unk2C)->unk298);
            off.x = 0.0f;
            off.y = 0.0f;
            off.z = SLOT_PTR(Man, arg0->unk2C)->unk2D8;
            func_8012E374(&SLOT_PTR(Man, arg0->unk30)->unkFC, &off, SLOT_PTR(Man, arg0->unk30)->unk10C, &pos);
            pos.y = SLOT_PTR(Man, arg0->unk2C)->unkFC.y;
            func_8012ECA0(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &pos, &speed);
            func_80131BD0(SLOT_PTR(Man, arg0->unk2C), &speed);
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100) {
                func_8011B524(arg0);
            }
            if (SLOT_PTR(Man, arg0->unk30)->unkF0 & 4) {
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x2ED2, 0);
                break;
            }
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x1000000) ? 0x2ED3 : 0x2ECF, 0);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        if (!(SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100)) {
            func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
        }
        break;
    case 2:
        if (!(SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100)) {
            func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
        }
        func_8012F660(arg0, 0);
        break;
    case 3:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_800EC880(SLOT_PTR(Man, arg0->unk2C), 4);
            func_800EC8EC(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C));
            func_8011CF9C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), SLOT_PTR(void, arg0->unk2C));
            SLOT_PTR(Man, arg0->unk2C)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk2C)->unk10C, 0x800);
            SLOT_PTR(Man, arg0->unk30)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk30)->unk10C, 0x800);
            func_8011B524(arg0);
            anim = 0x2ECF;
            if (SLOT_PTR(Man, arg0->unk30)->unk78 & 0x1000000) {
                func_800EC880(SLOT_PTR(Man, arg0->unk2C), 5);
                anim = 0x2ED3;
            }
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), anim, 0);
            SLOT_PTR(Man, arg0->unk2C)->unk18--;
        }
        if (!(SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100)) {
            func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
        }
        break;
    case 4:
        SLOT_PTR(Man, arg0->unk2C)->unk2D8 = func_8012EA74(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &SLOT_PTR(Man, arg0->unk30)->unkFC);
        func_80134420(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0);
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
    case 5:
        if (func_801356A4(SLOT_PTR(Man, arg0->unk2C), 0)) {
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        SLOT_PTR(Man, arg0->unk30)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk2C)->unk10C, 0x800);
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = SLOT_PTR(Man, arg0->unk2C)->unk2D8;
        func_8012E374(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &off, SLOT_PTR(Man, arg0->unk2C)->unk10C, &pos);
        pos.y = SLOT_PTR(Man, arg0->unk30)->unkFC.y;
        func_8012ECA0(&SLOT_PTR(Man, arg0->unk30)->unkFC, &pos, &speed);
        func_80131BD0(SLOT_PTR(Man, arg0->unk30), &speed);
    case 6:
        if (SLOT_PTR(Man, arg0->unk30)->unk9C & 0x18) {
            func_8012C9B0(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0, 4.0f, 0, 2);
        }
        func_8012F660(arg0, 0x80);
        break;
    case 7:
        func_8012C9B0(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0, 1.0f, 0, 2);
        func_8012F660(arg0, 0);
        break;
    }
}
