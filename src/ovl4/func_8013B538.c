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
    Man *unk2C;
    Man *unk30;
} Task;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EC698 */
void func_800EB6D4(Man *, s32);
void func_800EC698(Man *, s32, s32);
#endif
void func_800EC880(Man *, s32);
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

void func_8013B538(Task *arg0) {
    s32 kind;

    switch (arg0->unk2C->unk18) {
    case 0:
        arg0->unk2C->unkEA = 0;
        switch (arg0->unk2C->unk14) {
        case 0x75:
            kind = 0x10F;
            break;
        case 0x76:
            kind = 0x110;
            break;
        }
        if (arg0->unk2C->unk14 == 0xC0) {
            func_800EC880(arg0->unk2C, 0x4B);
            func_8012F848(arg0->unk2C, 0x330D, 3);
        } else {
            func_800EC698(arg0->unk2C, arg0->unk0, kind);
            func_8012F848(arg0->unk2C, func_80130878(arg0->unk2C, 0), 3);
        }
        arg0->unk2C->unk18++;
        break;
    case 1:
        if (func_80139F10(arg0->unk2C, arg0->unk30)) {
            if (arg0->unk2C->unkEA & 8) {
                func_800EC990(arg0->unk2C, arg0->unk30, 0);
            }
            arg0->unk2C->unk18++;
        }
    case 2:
        if (!(arg0->unk2C->unkEA & 8)) {
            D_80162A7C &= ~D_8014DB60[arg0->unk0];
        }
        func_8013A63C(arg0->unk2C, 0);
        func_801399B0(arg0->unk2C, arg0->unk30, 1);
        if (arg0->unk2C->unkA2 <= 0) {
            func_8012FFF0(arg0->unk2C);
            if (arg0->unk2C->unkEA & 8) {
                func_800EB6D4(arg0->unk2C, 0x30);
            } else {
                func_80139E74(arg0->unk2C);
            }
        }
        break;
    }
}
