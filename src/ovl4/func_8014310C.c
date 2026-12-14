#include "common.h"

typedef struct Sub2E4 {
    u8 pad0[6];
    s8 unk6;
} Sub2E4;
typedef struct Sub354 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
} Sub354;
typedef struct Actor {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x3C - 0x1C];
    s32 unk3C;
    u8 pad40[0x80 - 0x40];
    u16 unk80;
    u16 pad82;
    u16 unk84;
    u8 pad86[0xA2 - 0x86];
    s16 unkA2;
    u8 padA4[0xEF - 0xA4];
    u8 unkEF;
    u8 padF0[0x2E4 - 0xF0];
    SLOT_OF(Sub2E4) unk2E4;
    u8 pad2E8[0x354 - 0x2E8];
    SLOT_OF(Sub354) unk354;
} Actor;
typedef struct Task {
    u8 pad0[0x2C];
    SLOT_OF(Actor) unk2C;
} Task;
typedef struct Entry {
    s32 unk0;
    s32 unk4;
    u8 pad8[0xB4 - 8];
} Entry;

extern Entry D_8016AE10[];

void func_80141880(Actor *, s32);
void func_800EB948(Actor *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 */
s32 func_801128C8(Actor *, s32, s32);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Actor *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Actor *, s32, s32);
#endif
s32 func_801356A4(Actor *, s32);
void func_80140694(Actor *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(Actor *);
#endif

void func_8014310C(Task *arg0) {
    Actor *a = SLOT_PTR(Actor, arg0->unk2C);
    s32 anim;

    switch (a->unk18) {
    case 0:
        if ((a->unkEF & 1) && func_80142E24(a) == 3) {
            func_80141880(a, 0);
        }
        func_8012F848(a, func_80130364(arg0, 1, 0), 2);
        func_80134420(a, 0, 0);
        a->unk18++;
    case 1:
        a->unk80 |= 1;
        if (func_801356A4(a, 0)) {
            func_800EB948(a, 2);
        }
        break;
    case 2:
        if ((SLOT_PTR(Sub354, a->unk354)->unk26 & 8)
            || (SLOT_PTR(Sub354, a->unk354)->unk24 >= 0xAE && SLOT_PTR(Sub354, a->unk354)->unk24 <= 0xBB)
            || (SLOT_PTR(Sub354, a->unk354)->unk24 >= 0x16F && SLOT_PTR(Sub354, a->unk354)->unk24 <= 0x17B)
            || (s16)SLOT_PTR(Sub354, a->unk354)->unk24 == 0x93) {
            a->unk84 |= 1;
            anim = 0x3056;
        } else {
            anim = 0x3306;
        }
        func_8012F848(a, anim, 2);
        if (a->unkA2 == 2) {
            func_80141880(a, 4);
        }
        if (a->unkA2 <= 0) {
#ifdef TARGET_PC
            if (SLOT_PTR(Sub2E4, a->unk2E4)->unk6 && func_801128C8((struct Man *)a, 0, 9)) {
#else
            if (a->unk2E4->unk6 && func_801128C8(a, 0, 9)) {
#endif
                func_80140694(a, 1);
            }
            func_800EB948(a, 3);
        }
        break;
    case 3:
        if (a->unkEF & 1) {
            D_8016AE10[a->unk3C].unk4 = D_8016AE10[a->unk3C].unk0;
            if (a->unk84 & 1) {
                anim = 0x3058;
            } else {
                anim = 0x3307;
            }
            anim += func_80142E24(a);
        } else {
            if (a->unk84 & 1) {
                anim = 0x3057;
            } else {
                anim = 0x330A;
            }
        }
        func_8012F848(a, anim, 1);
        func_8012F660(arg0, 0);
        break;
    }
}
