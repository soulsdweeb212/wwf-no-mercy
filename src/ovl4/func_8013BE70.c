#include "common.h"

typedef struct { char p0[0x18]; s8 b18; } Sub310;
typedef struct E {
    char p0[0x18]; s32 f18; char p1C[0x66]; s16 h82; u16 h84; char p86[4]; u16 h8A; char p8C[0x16]; s16 hA2; char pA4[0x5C]; f32 f100; char p104[0x184]; s32 f288; f32 f28C; s32 f290; char p294[0x5C]; u8 b2F0; u8 b2F1; char p2F2[0x1E]; SLOT_OF(Sub310) f310;
} E;
typedef struct { char p0[0x2C]; SLOT_OF(E) f2C; s32 f30; } A;
void func_800EB948(E *, s32);
void func_800EC880(E *, s32);
void func_800EC8EC(E *, E *);
void func_800ED6E8(E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(E *, E *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(E *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(E *, f32);
void func_8012C928(E *, f32, s32, s32);
#endif
void func_8012F660(A *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848, func_80131BD0 and func_80139F10 */
void func_8012F848(E *, s32, s32);
void func_80131BD0(E *, void *);
s32 func_80139F10(E *, s32);
#endif
extern f64 D_80151C60;
extern f64 D_80151C68;

void func_8013BE70(A *a) {
    f32 f;

    switch (SLOT_PTR(E, a->f2C)->f18) {
    case 0:
        SLOT_PTR(E, a->f2C)->h8A |= 0x40;
        func_800EC880(SLOT_PTR(E, a->f2C), 0x3D);
        func_8012F848(SLOT_PTR(void, a->f2C), 0x322B, 0xE);
        SLOT_PTR(E, a->f2C)->f18++;
        break;
    case 1:
        SLOT_PTR(E, a->f2C)->h8A |= 0x40;
        if (SLOT_PTR(E, a->f2C)->hA2 == 1) {
            SLOT_PTR(E, a->f2C)->f288 = 0;
            SLOT_PTR(E, a->f2C)->f28C = -8.0f;
            SLOT_PTR(E, a->f2C)->f290 = 0;
            func_8012F848(SLOT_PTR(void, a->f2C), 0x322C, 9);
            SLOT_PTR(E, a->f2C)->h82 = 1;
            SLOT_PTR(E, a->f2C)->b2F0 = 0;
            SLOT_PTR(E, a->f2C)->b2F1 = 0xFF;
            func_800EB948(SLOT_PTR(E, a->f2C), 2);
        }
        break;
    case 2:
        SLOT_PTR(E, a->f2C)->h8A |= 0x40;
        func_8012C928(SLOT_PTR(void, a->f2C), 4.0f, 0, 0xFFFFE);
        if (!(SLOT_PTR(E, a->f2C)->h84 & 1) && func_80139F10(SLOT_PTR(void, a->f2C), SLOT_PTR(void, a->f30))) {
            SLOT_PTR(E, a->f2C)->h84 |= 1;
        }
        func_80131BD0(SLOT_PTR(void, a->f2C), &SLOT_PTR(E, a->f2C)->f288);
        SLOT_PTR(E, a->f2C)->f28C += D_80151C60;
        if (SLOT_PTR(E, a->f2C)->f100 <= D_80151C68) {
            SLOT_PTR(E, a->f2C)->f100 = 161.5f;
            func_8012F848(SLOT_PTR(void, a->f2C), 0x322D, 9);
            SLOT_PTR(E, a->f2C)->b2F0 = 1;
            SLOT_PTR(E, a->f2C)->b2F1 = 2;
            SLOT_PTR(E, a->f2C)->f18++;
        }
        break;
    case 3:
        if (!(SLOT_PTR(E, a->f2C)->h84 & 1) && func_80139F10(SLOT_PTR(void, a->f2C), SLOT_PTR(void, a->f30))) {
            SLOT_PTR(E, a->f2C)->h84 |= 1;
        }
        SLOT_PTR(E, a->f2C)->h8A |= 0x2000;
        f = 4.0f;
        func_8012C00C(SLOT_PTR(void, a->f2C), f);
        func_8012C928(SLOT_PTR(void, a->f2C), f, 0, 0xFFFFE);
        if (SLOT_PTR(E, a->f2C)->h84 & 1) {
            func_8012F660(a, 0);
        } else if (SLOT_PTR(E, a->f2C)->hA2 <= 0) {
            func_8011D05C(SLOT_PTR(void, a->f2C), SLOT_PTR(Sub310, SLOT_PTR(E, a->f2C)->f310)->b18);
            func_800EC880(SLOT_PTR(E, a->f2C), 0x19);
            func_800EC8EC(SLOT_PTR(E, a->f2C), SLOT_PTR(E, a->f2C));
            func_80112074(SLOT_PTR(void, a->f2C), SLOT_PTR(void, a->f2C));
            func_800ED6E8(SLOT_PTR(E, a->f2C));
        }
        break;
    }
}
