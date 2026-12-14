#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x86];
    s16 unkA2;
    char padA4[0x46];
    u8 unkEA;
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
s32 func_801118D8(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);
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

void func_8013B9E0(Task *arg0) {
    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        if (func_801118D8(arg0)) {
            SLOT_PTR(Man, arg0->unk2C)->unkEA = 0;
            func_800EC698(SLOT_PTR(void, arg0->unk2C), arg0->unk0, 0x116);
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk2C), 0), 1);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 1:
        if (func_80139F10(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30))) {
            if (SLOT_PTR(Man, arg0->unk2C)->unkEA & 8) {
                func_800EC990(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0);
            }
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
    case 2:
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
