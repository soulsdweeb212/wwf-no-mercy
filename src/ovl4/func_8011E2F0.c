#include "common.h"

typedef struct E {
    char p0[0x18]; s32 f18; char p1C[0x44]; s32 f60; char p64[0x10]; s32 f74; char p78[0xA]; u16 h82; u16 h84; char p86[4]; u16 h8A; char p8C[0x16]; s16 hA2; s16 hA4; s16 hA6; char pA8[0xA]; s16 hB2; char pB4[0x18]; u16 hCC; char pCE[0x2E]; f32 fFC; char p100[0xC]; s32 f10C;
} E;
typedef struct { char p0[0x2C]; SLOT_OF(E) f2C; SLOT_OF(E) f30; } A;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(E *, s32);
#endif
void func_800EBBF4(E *, f32 *);
void func_800EC880(E *, s32);
void func_800EC8EC(E *, E *);
void func_800ED6E8(E *);
s32 func_800ED954(E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(E *, E *);
#endif
s32 func_8011241C(E *, E *, s32);
s32 func_8011CD3C(E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(E *, f32);
void func_8012C928(E *, f32, s32, s32);
#endif
s32 func_8012E040(s32);
s32 func_8012F660(A *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_8012FFF0 */
void func_8012F848(E *, s32, s32);
void func_8012FFF0(E *);
#endif
void func_80130180(E *);
void func_80132C30(E *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(E *, s32, s32);
#endif
void func_801356A4(E *, s32);
extern s32 D_80097EC0;
extern s32 D_8014D1E8[];
extern f64 D_80150C10;
extern f64 D_80150C18;

void func_8011E2F0(A *a) {
    s32 x;
    s32 y;

    switch (SLOT_PTR(E, a->f2C)->f18) {
    case 0:
        if (SLOT_PTR(E, a->f2C)->h84 & 1) {
            if (D_80097EC0 & 0x10000) {
                func_8012F848(SLOT_PTR(E, a->f2C), 0x2F78, 2);
            } else {
                func_8012F848(SLOT_PTR(E, a->f2C), 0x2F77, 2);
            }
        } else {
            if (SLOT_PTR(E, a->f2C)->h82 & 2) {
                SLOT_PTR(E, a->f2C)->h82 &= 0xF800;
                SLOT_PTR(E, a->f2C)->h82 |= 4;
                SLOT_PTR(E, a->f2C)->f10C = D_8014D1E8[SLOT_PTR(E, a->f2C)->f60];
                func_800EBBF4(SLOT_PTR(E, a->f2C), &SLOT_PTR(E, a->f2C)->fFC);
                if (SLOT_PTR(E, a->f2C)->f74 & 0x1000) {
                    x = 0x326F;
                } else if (SLOT_PTR(E, a->f2C)->f74 & 0x400) {
                    x = 0x326C;
                } else {
                    x = 0x326D;
                    if (SLOT_PTR(E, a->f2C)->f60 == 0 && SLOT_PTR(E, a->f2C)->fFC > D_80150C10 && SLOT_PTR(E, a->f2C)->fFC < D_80150C18) {
                        x = 0x326C;
                    }
                }
            } else {
                func_80134420(SLOT_PTR(E, a->f2C), 0, 0);
                if (func_8012E040(0xC8)) {
                    SLOT_PTR(E, a->f2C)->h82 &= 0xF800;
                    SLOT_PTR(E, a->f2C)->h82 |= 4;
                    x = 0x2F70;
                    if (SLOT_PTR(E, a->f2C)->f74 & 0x2000000) {
                        x = 0x2F6F;
                    }
                } else {
                    SLOT_PTR(E, a->f2C)->h82 &= 0xF800;
                    SLOT_PTR(E, a->f2C)->h82 |= 2;
                    x = 0x2F72;
                    if (SLOT_PTR(E, a->f2C)->f74 & 0x2000000) {
                        x = 0x2F71;
                    }
                }
            }
            func_8012F848(SLOT_PTR(E, a->f2C), x, 2);
        }
        SLOT_PTR(E, a->f2C)->f18++;
        break;
    case 1:
        switch (SLOT_PTR(E, a->f2C)->hA6) {
        case 0x326C:
        case 0x326D:
        case 0x326F:
            if (SLOT_PTR(E, a->f2C)->hA4 >= 0x16) {
                SLOT_PTR(E, a->f2C)->h8A |= 0x6000;
                func_8012C00C(SLOT_PTR(E, a->f2C), 8.0f);
                func_8012C928(SLOT_PTR(E, a->f2C), 2.0f, 0, 0xFFFFE);
            }
            break;
        case 0x2F6F:
        case 0x2F70:
        case 0x2F71:
        case 0x2F72:
            func_801356A4(SLOT_PTR(E, a->f2C), 0);
            y = 0x300;
            if (SLOT_PTR(E, a->f2C)->hCC & 1) {
                y = 0xC00;
            }
            SLOT_PTR(E, a->f2C)->h82 |= 1;
            func_8012C928(SLOT_PTR(E, a->f2C), 2.0f, y, 0xFFFFE);
            SLOT_PTR(E, a->f2C)->h82 &= 0xFFFE;
            break;
        }
        if (SLOT_PTR(E, a->f2C)->hA2 <= 0) {
            func_8012FFF0(SLOT_PTR(E, a->f2C));
            if (SLOT_PTR(E, a->f2C)->h82 & 2) {
                func_800EC880(SLOT_PTR(E, a->f2C), 0x12);
                func_800EC8EC(SLOT_PTR(E, a->f2C), SLOT_PTR(E, a->f2C));
                func_80112074(SLOT_PTR(E, a->f30), SLOT_PTR(E, a->f2C));
                func_800EB6D4(SLOT_PTR(E, a->f2C), 0x30);
                SLOT_PTR(E, a->f2C)->hB2 = func_8011241C(SLOT_PTR(E, a->f2C), SLOT_PTR(E, a->f30), 0);
                func_80132C30(SLOT_PTR(E, a->f2C), 0, 0);
                break;
            }
            switch (SLOT_PTR(E, a->f2C)->hA6) {
            case 0x326C:
                x = 0x17;
                break;
            case 0x326D:
                x = 0x18;
                break;
            default:
                x = 0x11;
                break;
            }
            func_800EC880(SLOT_PTR(E, a->f2C), x);
            func_800EC8EC(SLOT_PTR(E, a->f2C), SLOT_PTR(E, a->f2C));
            func_80112074(SLOT_PTR(E, a->f30), SLOT_PTR(E, a->f2C));
            if ((SLOT_PTR(E, a->f2C)->h82 & 4) && func_8011CD3C(SLOT_PTR(E, a->f2C)) < 0x19 && func_800ED954(SLOT_PTR(E, a->f2C))) {
                func_80130180(SLOT_PTR(E, a->f2C));
                func_8012F848(SLOT_PTR(E, a->f2C), (SLOT_PTR(E, a->f2C)->h8A & 1) ? 0x2F83 : 0x2F82, 1);
                SLOT_PTR(E, a->f2C)->f18++;
                break;
            }
            func_800ED6E8(SLOT_PTR(E, a->f2C));
        }
        break;
    case 2:
        SLOT_PTR(E, a->f2C)->h8A |= 0x6000;
        func_8012C00C(SLOT_PTR(E, a->f2C), 8.0f);
        func_8012C928(SLOT_PTR(E, a->f2C), 2.0f, 0, 0xFFFFE);
        if (func_8012F660(a, 0x200)) {
            SLOT_PTR(E, a->f2C)->hB2 = func_8011241C(SLOT_PTR(E, a->f2C), SLOT_PTR(E, a->f30), 0);
            func_80132C30(SLOT_PTR(E, a->f2C), 0, 0);
        }
        break;
    }
}
