#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Move {
    char pad0[0x11];
    s8 unk11;
    char pad12[0x12];
} Move;                                 /* 0x24 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x24];
    s32 unk3C;
    char pad40[0xAF];
    u8 unkEF;
    char padF0[0xC];
    Vec3 unkFC;
    char pad108[0x314 - 0x108];
    s8 unk314;
    s16 unk316;
    s16 unk318;
    s16 unk31A;
    s16 unk31C;
    char pad31E[0x2];
    Move unk320;
    char pad344[0x358 - 0x344];
} Man;                                  /* 0x358 */
typedef struct Item {
    s32 unk0;
    s32 unk4;                           /* kind */
    s32 unk8;                           /* holder */
    s32 unkC;                           /* last holder */
    s32 unk10;                          /* last one hit */
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    char pad22[0x22];
    Vec3 unk44;                         /* position */
    char pad50[0x10];
    Vec3 unk60;                         /* speed */
    char pad6C[0x10];
    Vec3 unk7C;                         /* acceleration */
    char pad88[0x20];
    Vec3 unkA8;
} Item;                                 /* 0xB4 */
extern Man D_80159990[];
extern Item D_8016AE10[];
#ifdef TARGET_PC
/* PC: D_800A6040 is inside the object at D_800A5FB8. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A5FB8[];
#define D_800A6040 ((Move *)(D_800A5FB8 + 0x88))
#else
extern Move D_800A6040[];
#endif
extern u8 D_8014DF80[];
void bcopy(void *, void *, s32);
s32 func_8012069C(Man *, s32, s32);
void func_80121330(Man *, s32, s32);
s32 func_8012DFF4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012EAC4 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
void func_80141D70(s32, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801445F8 */
s32 func_801445F8(s32, s32, s32);
#endif

/* a thrown item: has it hit a man or another item? TRUE when a man catches it */
s32 func_80141508(s32 index) {
    Vec3 dir;
    Item *item = &D_8016AE10[index];
    Man *man;
    s32 hit;
    s32 part;
    f32 height;

    hit = func_8012069C(&D_80159990[item->unkC], index, 0x18);
    if (hit == -1) {
        return 0;
    }
    if (hit != item->unk10) {
        item->unk10 = hit;
        if (hit < 0x64) {
            man = &D_80159990[hit];
            man->unk314 = item->unkC;
            man->unk316 = 0;
            man->unk318 = item->unk4 * 5 + 0x6F;
            man->unk31A = 0;
            man->unk31C = 0;
            bcopy(&D_800A6040[man->unk318], &man->unk320, sizeof(Move));
            height = item->unk44.y - man->unkFC.y;
            if (height > 140.0) {
                part = 0;
            } else if (height > 70.0) {
                part = 2;
            } else {
                part = 3;
            }
            man->unk320.unk11 = part;
            func_80121330(&D_80159990[item->unkC], hit, 0x100000);
            if (man->unk14 == 0x90) {
                if (man->unk320.unk11 == 3) {
                    item->unk20 = (item->unk20 & ~0x80) | 0x20;
                } else {
                    item->unk8 = hit;
                    item->unkC = hit;
                    item->unk20 = 0;
                    man->unkEF |= D_8014DF80[item->unk4];
                    man->unk3C = index;
                    return 1;
                }
            } else {
                func_801445F8(hit, index, 1);
                return 0;
            }
        } else {
            func_801445F8(0, index, 1);
            func_8012EAC4(func_8012EA9C(&item->unk44, &D_8016AE10[hit - 100].unk44), 1.0f, &dir);
            func_80141D70(hit - 0x64, 9, &dir);
            item->unk20 = (item->unk20 & ~0x80) | 0x10;
            item->unkA8 = item->unk44;
            item->unk60.x *= 0.1;
            item->unk60.z *= 0.1;
            item->unk7C.x = -(item->unk60.x * 0.2);
            item->unk7C.z = -(item->unk60.z * 0.2);
            item->unk60.y = func_8012DFF4() % 7 + 10.0;
            item->unk7C.y = -1.75f;
        }
    }
    return 0;
}
