#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    char pad82[0x20];
    s16 unkA2;
    char padA4[0x10];
    s16 unkB4;
    char padB6[0x34];
    u8 unkEA;
    char padEB[0x205];
    u8 unk2F0;
} Man;
typedef struct Task {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EC698 */
void func_800EB6D4(Man *, s32);
void func_800EC698(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(Man *, Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801399B0 */
void func_801399B0(Man *, Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80139E74 */
void func_80139E74(Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80139F10 */
s32 func_80139F10(Man *, Man *);
#endif
void func_8013A63C(Man *, s32);

void func_8013B34C(Task *arg0) {
    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        SLOT_PTR(Man, arg0->unk2C)->unkEA = 0;
        func_800EC698(SLOT_PTR(void, arg0->unk2C), arg0->unk0, (SLOT_PTR(Man, arg0->unk2C)->unk14 == 0x73) ? 0x10D : 0x10E);
        func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk2C), 0), 3);
        if (SLOT_PTR(Man, arg0->unk30)->unk80 & 8) {
            SLOT_PTR(Man, arg0->unk30)->unkB4 += SLOT_PTR(Man, arg0->unk2C)->unk2F0 >> 1;
        }
        func_80134420(SLOT_PTR(void, arg0->unk2C), NULL, 0);
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        break;
    case 1:
        if (func_801356A4(SLOT_PTR(Man, arg0->unk2C), 0)) {
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 2:
        if (func_80139F10(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30))) {
            if (SLOT_PTR(Man, arg0->unk2C)->unkEA & 8) {
                func_800EC990(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0);
            }
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
    case 3:
        if (!(SLOT_PTR(Man, arg0->unk2C)->unkEA & 8)) {
            D_80162A7C &= ~D_8014DB60[arg0->unk0];
        }
        func_8013A63C(SLOT_PTR(Man, arg0->unk2C), 0);
        func_801399B0(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 1);
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012FFF0(SLOT_PTR(void, arg0->unk2C));
            if (SLOT_PTR(Man, arg0->unk2C)->unkEA & 8) {
                func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x30);
            } else {
                func_80139E74(SLOT_PTR(void, arg0->unk2C));
            }
        }
        break;
    }
}
