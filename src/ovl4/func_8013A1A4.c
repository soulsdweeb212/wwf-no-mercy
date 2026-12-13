#include "common.h"

typedef struct Man {
    s32 unk0;
    char pad4[4];
    s32 unk8;
    s32 unkC;
    char pad10[4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x6E];
    u16 unk8A;
    char pad8C[0x12];
    s16 unk9E;
    char padA0[0x12];
    s16 unkB2;
    char padB4[0x35];
    u8 unkE9;
} Man;

void func_80017780(s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(void *, void *, s32);
#endif
void func_8012265C(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132FFC */
s32 func_80132FFC(Man *, s32, s32, s32);
#endif

s32 func_8013A1A4(Man *man, Man *other) {
    func_8012265C(other, man, 0);
    if (other->unkC != man->unk9E) {
        if (man->unk8A & 2) {
            if (man->unk14 != 0x82) {
                if (func_80132FFC(man, 0, 0, 2) != 0) {
                    func_80017780(man->unk9E, 0x15);
                    func_800EC990(man, other, 1);
                    func_800EB6D4(man, 0x68);
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        if (((man->unk14 == 0x4C && man->unkB2 < 3) || func_80132FFC(man, 0, 0, 2) != 0) && !(man->unkE9 & 1)) {
            func_80017780(man->unk9E, 0x15);
            func_800EC990(man, other, 1);
            man->unk8 = other->unk9E;
            other->unk0 = man->unk9E;
            other->unk8 = man->unk9E;
            func_800EB6D4(man, 0x4C);
            man->unk18 = 3;
            return 1;
        }
        return 0;
    }
    return 0;
}
