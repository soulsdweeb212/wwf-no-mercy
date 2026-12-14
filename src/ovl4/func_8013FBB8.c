#include "common.h"

typedef struct {
    char pad0[0x18];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x62];
    u16 unk8A;
    char pad8C[0x16];
    s16 unkA2;
    char padA4[0xE];
    s16 unkB2;
    char padB4[0x35];
    u8 unkE9;
    char padEA[0x22];
    s32 unk10C;
    char pad110[0x188];
    s32 unk298;
    char pad29C[0x50];
    u8 unk2EC;
} S0;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    char pad18[8];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(S0) unk2C;
} Arg0;
s32 func_8013FEF4(S0 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C, func_8012F848 and func_8012FFF0 */
void func_8012F848(S0 *, s32, s32);
void func_8012C00C(S0 *, f32);
void func_8012FFF0(S0 *);
#endif
s32 func_800ED9C4();
void func_800EB948(S0 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC484 */
void func_800EC484(S0 *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
void func_800EBA84(S0 *, s32, s32, s32);
void func_800EB6D4(S0 *, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8013FE48(Arg0 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(S0 *, f32, s32, s32);
#endif

void func_8013FBB8(Arg0 *arg0) {
    S0 *s0 = SLOT_PTR(S0, arg0->unk2C);

    switch (s0->unk18) {
    case 0:
        func_8012F848(s0, func_8013FEF4(s0), 6);
        s0->unkB2 = 0x3C;
        s0->unk18++;
    case 1:
        func_8012C00C(s0, 8.0f);
        s0->unk8A |= 0x6000;
        if (s0->unkA2 > 0) {
            break;
        }
        func_8012FFF0(s0);
        if (!func_800ED9C4() && (arg0->unk20 & 0x10)) {
            func_8012F848(s0, 0x2F8B, 1);
            s0->unk18++;
            break;
        }
        func_800EB948(s0, 3);
        break;
    case 2:
        func_800EC484(s0, arg0->unk22);
        func_800EBA84(s0, s0->unk24, 0x71, 0x200);
        if (arg0->unk14 != 0) {
            func_800EB6D4(s0, 0x1B);
            s0->unk18 = 2;
            return;
        }
        if ((arg0->unk20 & 0x20) && !(s0->unkE9 & 1)) {
            func_8012F848(s0, 0x2F8C, 1);
            s0->unk18 = 5;
            return;
        }
        s0->unkB2--;
        if (arg0->unk20 & 0x10) {
            if (s0->unkB2 < 0) {
                s0->unk18++;
                return;
            }
            if (arg0->unk20 & 0x8000) {
                func_800EB6D4(s0, 0x50);
                s0->unk18 = 7;
                return;
            }
            if (arg0->unk20 & 0x4000) {
                func_800EB6D4(s0, 0x25);
                return;
            }
        } else {
            s0->unk18++;
        }
        break;
    case 3:
        func_8012F848(s0, 0x2F7D, 1);
        s0->unk298 = func_8012E294(s0->unk24, s0->unk10C) / s0->unk2EC;
        s0->unk18++;
        break;
    case 4:
        s0->unk10C = func_8012E13C(s0->unk10C, s0->unk298);
        func_8012C00C(s0, 4.0f);
        if (s0->unkA2 <= 0) {
            func_8013FE48(arg0);
        }
        break;
    case 5:
        func_8012C00C(s0, 4.0f);
        if (s0->unkA2 <= 0) {
            func_8013FE48(arg0);
        }
        break;
    }
    func_8012C928(s0, 2.0f, 0, 0xFFFFE);
}
