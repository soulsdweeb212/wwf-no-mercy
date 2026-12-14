#include "common.h"

typedef struct W {
    char pad0[0x78];
    s32 unk78;
    char pad7C[4];
    u16 unk80;
    u16 unk82;
    char pad84[2];
    u16 unk86;
    char pad88[0x16];
    s16 unk9E;
    char padA0[0x4F];
    u8 unkEF;
    char padF0[0xC];
    s32 unkFC;
    char pad100[0xC];
    s32 unk10C;
} W;
typedef struct A {
    char pad0[0x2C];
    SLOT_OF(W) unk2C;
    SLOT_OF(W) unk30;
} A;
void func_800EBBF4(W *, s32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(W *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
s32 func_80130878(W *, s32);
#endif
s32 func_80125F5C(A *);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(W *, s32, s32);
#endif

void func_80125D44(A *arg0) {
    s32 anim;
    s32 base;
    s32 flags;

    if (SLOT_PTR(W, arg0->unk2C)->unk82 & 2) {
        SLOT_PTR(W, arg0->unk2C)->unk78 |= 0x20;
        func_800EBBF4(SLOT_PTR(W, arg0->unk2C), &SLOT_PTR(W, arg0->unk2C)->unkFC);
        func_8012F848(SLOT_PTR(void, arg0->unk2C), (SLOT_PTR(W, arg0->unk2C)->unk78 & 4) ? 0x2E7F : 0x2E7E, 2);
        return;
    }
    if ((SLOT_PTR(W, arg0->unk30)->unk80 & 0x20) && (SLOT_PTR(W, arg0->unk2C)->unk82 & SLOT_PTR(W, arg0->unk30)->unk82 & 0x3C5)) {
        if (SLOT_PTR(W, arg0->unk30)->unk86 & 0x220) {
            SLOT_PTR(W, arg0->unk2C)->unk78 |= 8;
            if (SLOT_PTR(W, arg0->unk2C)->unk78 & 0x400000) {
                func_800EC698(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(W, arg0->unk2C)->unk9E, 0x5E);
                base = func_80130878(SLOT_PTR(void, arg0->unk2C), 0);
                func_8012F848(SLOT_PTR(void, arg0->unk2C), base, 3);
                return;
            }
            if (SLOT_PTR(W, arg0->unk2C)->unk78 & 4) {
                anim = (SLOT_PTR(W, arg0->unk30)->unk86 & 0x40) ? 0x5C : 0x58;
            } else {
                anim = (SLOT_PTR(W, arg0->unk30)->unk86 & 0x40) ? 0x5A : 0x56;
            }
            func_800EC698(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(W, arg0->unk2C)->unk9E, anim);
            base = func_80130878(SLOT_PTR(void, arg0->unk2C), 0);
            func_8012F848(SLOT_PTR(void, arg0->unk2C), base, 3);
            return;
        }
        if (!(SLOT_PTR(W, arg0->unk30)->unkEF & 1)
            && func_8012E0DC(func_8012E294(SLOT_PTR(W, arg0->unk2C)->unk10C, SLOT_PTR(W, arg0->unk30)->unk10C)) >= 0x71D) {
            SLOT_PTR(W, arg0->unk2C)->unk78 |= 8;
            anim = (SLOT_PTR(W, arg0->unk2C)->unk78 & 4) ? 0x58 : 0x56;
            func_800EC698(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(W, arg0->unk2C)->unk9E, anim);
            base = func_80130878(SLOT_PTR(void, arg0->unk2C), 0);
            func_8012F848(SLOT_PTR(void, arg0->unk2C), base, 3);
            return;
        }
    }
    if (func_80125F5C(arg0)) {
        func_8012F848(SLOT_PTR(void, arg0->unk2C), 0x2E7D, 3);
        return;
    }
    flags = SLOT_PTR(W, arg0->unk2C)->unk78;
    base = (flags & 1) ? 0x2E78 : 0x2E74;
    flags &= 4;
    func_8012F848(SLOT_PTR(void, arg0->unk2C), base + (flags != 0), 3);
}
