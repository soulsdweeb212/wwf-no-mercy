#include "common.h"

typedef struct E8 {
    char pad0[0x18];
    f32 unk18[3];
    char pad24[2];
    u16 unk26;
    u16 unk28;
} E8;
typedef struct P110 {
    char pad0[0x82];
    u16 unk82;
    u16 unk84;
    u16 unk86;
    char pad88[0x348 - 0x88];
    SLOT_OF(E8) unk348;
} P110;
typedef struct A110 {
    char pad0[0x20];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(P110) unk2C;
    SLOT_OF(P110) unk30;
} A110;
extern u32 D_80097EC0;
extern f64 D_80150898;
extern f64 D_801508A0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(P110 *, s32);
#endif
s32 func_80120398(P110 *);
s32 func_801203D0(P110 *);
u16 func_8012C884(P110 *, s32, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(void *, f32, f32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(f32 *, f32 *);
#endif
void func_80141880(P110 *, s32);

#ifdef TARGET_PC
/* PC: arg1 is an angle, an s32 (func_8012EAC4's first argument), which the N64 declaration calls a void *. */
s32 func_80110A90(void *task, s32 arg1) {
    A110 *arg0 = task;
#else
s32 func_80110A90(A110 *arg0, void *arg1) {
#endif
    f32 sp10[3];
    P110 *s = SLOT_PTR(P110, arg0->unk2C);

    if ((D_80097EC0 & 0x10000) && (s->unk82 & 1) && !(s->unk86 & 0x20) && (arg0->unk20 & 1)) {
        func_8012EAC4(arg1, 45.0f, sp10);
        if (func_8012C884(s, 2, sp10)) {
            func_800EB6D4(s, 0xC8);
            return 1;
        }
    }
    if (s->unk82 & 2) {
        return 0;
    }
    if (s->unk86 & 0x28) {
        return 0;
    }
    func_8012EAC4(arg1, 50.0f, sp10);
    if (func_8012C884(s, 2, sp10) == 0) {
        return 0;
    }
    if (!(SLOT_PTR(E8, s->unk348)->unk28 & 0x10)) {
        return 0;
    }
    if ((arg0->unk20 & 8) && (s->unk86 & 2)) {
        if (D_80097EC0 & 0x10000) {
            func_800EB6D4(s, 0x6E);
            return 1;
        }
        if ((SLOT_PTR(E8, s->unk348)->unk26 & 2) ||
            ((SLOT_PTR(E8, s->unk348)->unk26 & 0x10) && (func_801203D0(s) || (D_80097EC0 & 0x2000)))) {
            if (func_8012EF14(sp10, SLOT_PTR(E8, s->unk348)->unk18) < D_80150898) {
                func_80141880(s, 0);
                func_800EB6D4(s, (SLOT_PTR(E8, s->unk348)->unk26 & 2) ? 0x9A : 0x9B);
                s->unk84 |= 1;
                return 1;
            }
        }
    }
    if (D_80097EC0 & 0x10000) {
        return 0;
    }
    if (arg0->unk20 & 4) {
        if (func_8012EF14(sp10, SLOT_PTR(E8, s->unk348)->unk18) < D_801508A0) {
            if (((SLOT_PTR(E8, s->unk348)->unk26 & 2) && func_80120398(s) && (SLOT_PTR(P110, arg0->unk30)->unk82 & 0x66)) ||
                ((SLOT_PTR(E8, s->unk348)->unk26 & 0x10) && func_801203D0(s)) ||
                (SLOT_PTR(E8, s->unk348)->unk26 & 0x30E8)) {
                func_800EB6D4(s, (SLOT_PTR(E8, s->unk348)->unk26 & 0x10E2) ? 0x9A : 0x9B);
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
