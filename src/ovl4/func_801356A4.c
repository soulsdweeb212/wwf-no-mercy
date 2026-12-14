#include "common.h"

typedef struct S356 {
    char pad0[0xB2];
    s16 unkB2;
    char pad1[0x10C - 0xB4];
    s32 unk10C;
    char pad2[0x288 - 0x110];
    char unk288[0x10];
    s32 unk298;
} S356;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_80131BD0 */
extern void func_80131BD0(void *, void *);
extern s32 func_8012E13C(s32, s32);
#endif

s32 func_801356A4(S356 *arg0, void *arg1) {
    void *p;
    if (arg0->unkB2 > 0) {
        p = arg0->unk288;
        func_80131BD0(arg0, p);
        if (arg1 != NULL) {
            func_80131BD0(arg1, p);
        }
        arg0->unk10C = func_8012E13C(arg0->unk10C, arg0->unk298);
    }
    arg0->unkB2--;
    return arg0->unkB2 <= 0;
}

typedef struct S361 {
    char pad0[0x2C];
    SLOT_OF(s32) unk2C;
} S361;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
extern void func_8012C00C(void *, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012F848 */
extern void func_8012C928(void *, f32, s32, s32);
extern void func_8012F848(void *, s32, s32);
#endif
extern void func_8012F660(void *, s32);

