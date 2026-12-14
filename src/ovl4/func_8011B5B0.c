#include "common.h"

typedef struct SP {
    char pad0[0x18];
    char unk18[0xC];
    s16 unk24;
} SP;
typedef struct SE {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[8];
    u16 unk84;
    char pad86[0x14];
    u16 unk9A;
    char pad9C[0x60];
    f32 unkFC;
    f32 unk100;
    char pad104[8];
    s32 unk10C;
    char pad110[0x1C8];
    f32 unk2D8;
    char pad2DC[0x6C];
    SLOT_OF(SP) unk348;
    char pad34C[4];
    SLOT_OF(void) unk350;
} SE;
typedef struct SO {
    char pad0[0x2C];
    SLOT_OF(SE) unk2C;
    SLOT_OF(SE) unk30;
} SO;
extern char D_80146C28[];
extern char D_80146C30[];
extern char D_80147E28[];
extern char D_80147E30[];
extern char D_8014B784[];
extern char D_8014B804[];
extern char D_8014BD0C[];
extern char D_8014C658[];
extern char D_8014C6D8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74, func_8012ED58, func_8012F848 and func_80134420 */
f32 func_8012EA74(f32 *, f32 *);
void func_80134420(SE *, s32, s32);
u16 func_8012ED58(void *);
void func_8012F848(SE *, s32, s32);
#endif
s32 func_801356A4(SE *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E374(f32 *, f32 *, s32, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0, func_8012ECA0 and func_80131BD0 */
void func_8012ECA0(f32 *, f32 *, f32 *);
void func_80131BD0(SE *, f32 *);
void func_8012C9B0(SE *, SE *, s32, f32, s32, s32);
#endif
void func_8012F660(SO *, s32);

void func_8011B5B0(SO *a) {
    f32 v0[3];
    f32 v1[3];
    f32 v2[3];
    SE *e;
    s32 n;
    s32 k;
    s32 k2;
    f32 f;

    e = SLOT_PTR(SE, a->unk2C);
    switch (e->unk18) {
    case 0:
        SLOT_PTR(SE, a->unk2C)->unk2D8 = func_8012EA74(&e->unkFC, &SLOT_PTR(SE, a->unk30)->unkFC);
        SLOT_PTR(SE, a->unk30)->unk84 = SLOT_PTR(SE, a->unk2C)->unk84;
        SLOT_PTR(SE, a->unk30)->unk78 = SLOT_PTR(SE, a->unk2C)->unk78;
        func_80134420(SLOT_PTR(SE, a->unk2C), 0, 0);
        SLOT_PTR(SE, a->unk2C)->unk9A = func_8012ED58(SLOT_PTR(SP, SLOT_PTR(SE, a->unk2C)->unk348)->unk18);
        e = SLOT_PTR(SE, a->unk2C);
        if (e->unk84 & 3) {
            if (e->unk9A & 0x300) {
                e->unk350 = PTR_SLOT(D_80146C28);
            }
            if (SLOT_PTR(SE, a->unk2C)->unk9A & 0xC00) {
                SLOT_PTR(SE, a->unk2C)->unk350 = PTR_SLOT(D_80146C30);
            }
            if (SLOT_PTR(SE, a->unk2C)->unk84 & 1) {
                n = 0x2EDB;
            } else {
                n = 0x2EDD;
            }
        } else if (e->unk84 & 0x3FC) {
            if (e->unk84 & 0x28) {
                e->unk350 = PTR_SLOT(D_8014BD0C);
            } else if (e->unk84 & 0xC0) {
                if (e->unk9A & 0x300) {
                    e->unk350 = PTR_SLOT(D_8014B784);
                }
                if (SLOT_PTR(SE, a->unk2C)->unk9A & 0xC00) {
                    SLOT_PTR(SE, a->unk2C)->unk350 = PTR_SLOT(D_8014B804);
                }
            } else if (e->unk84 & 0x300) {
                if (e->unk84 & 0x100) {
                    k = SLOT_PTR(SP, e->unk348)->unk24;
                    if (k == 0xC4 || k == 0xC6) {
                        e->unk350 = PTR_SLOT(D_8014C6D8);
                    } else {
                        e->unk350 = PTR_SLOT(D_8014C658);
                    }
                } else {
                    k2 = SLOT_PTR(SP, e->unk348)->unk24;
                    switch (k2) {
                    case 0xC9:
                    case 0xCB:
                        e->unk350 = PTR_SLOT(D_8014C658);
                        break;
                    default:
                        e->unk350 = PTR_SLOT(D_8014C6D8);
                        break;
                    }
                }
            } else {
                if (e->unk9A & 0x300) {
                    e->unk350 = PTR_SLOT(D_80147E28);
                }
                if (SLOT_PTR(SE, a->unk2C)->unk9A & 0xC00) {
                    SLOT_PTR(SE, a->unk2C)->unk350 = PTR_SLOT(D_80147E30);
                }
            }
            n = (SLOT_PTR(SE, a->unk2C)->unk84 & 0x14C) ? 0x32EE : 0x32EC;
        }
        SLOT_PTR(SE, a->unk30)->unk350 = SLOT_PTR(SE, a->unk2C)->unk350;
        func_8012F848(SLOT_PTR(SE, a->unk2C), n, 2);
        SLOT_PTR(SE, a->unk2C)->unk18++;
    case 1:
        if (func_801356A4(SLOT_PTR(SE, a->unk2C), 0)) {
            SLOT_PTR(SE, a->unk2C)->unk18++;
        }
        SLOT_PTR(SE, a->unk30)->unk10C = func_8012E13C(SLOT_PTR(SE, a->unk2C)->unk10C, 0x800);
        v0[0] = 0;
        v0[1] = 0;
        v0[2] = SLOT_PTR(SE, a->unk2C)->unk2D8;
        func_8012E374(&SLOT_PTR(SE, a->unk2C)->unkFC, v0, SLOT_PTR(SE, a->unk2C)->unk10C, v1);
        v1[1] = SLOT_PTR(SE, a->unk30)->unk100;
        func_8012ECA0(&SLOT_PTR(SE, a->unk30)->unkFC, v1, v2);
        func_80131BD0(SLOT_PTR(SE, a->unk30), v2);
    case 2:
        f = 4.0f;
        if (SLOT_PTR(SE, a->unk2C)->unk84 & 0x3FC) {
            f = 12.0f;
        }
        func_8012C9B0(SLOT_PTR(void, a->unk2C), SLOT_PTR(void, a->unk30), 0, f, 0, 0xFFFFE);
        func_8012F660(a, 0);
        break;
    }
}
