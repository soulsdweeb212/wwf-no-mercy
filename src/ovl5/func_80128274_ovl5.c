#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x801506A0 for a variable of its own; overlay 5's is D_801506A0_ovl5. */
#define D_801506A0 D_801506A0_ovl5
#endif

typedef struct {
    u8 unk0;
    s16 unk2, unk4, unk6, unk8, unkA;
    u8 name[0x44];
} Rec;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012865C_ovl5 */
s32 func_8012865C_ovl5(s32);
#endif
void func_801272A4_ovl5(Rec *, s32, s16 *);
s32 func_8012845C_ovl5(s32, s16 *, s32 *, s32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 */
u8 func_800D9AB0_ovl1(s32, s16, s16);
#endif
extern s16 D_801506A0[5];

s32 func_80128274_ovl5(s32 arg0, s32 arg1) {
    Rec rec;
    s32 group;
    s32 item;
    s32 id;
    s32 idx;
    s32 i;
    s32 n;
    s32 a;
    s32 b;

    id = func_8012865C_ovl5(arg1);
    func_801272A4_ovl5(&rec, id, D_801506A0);
    idx = func_8012845C_ovl5(id, D_801506A0, &group, &item);
    n = 0;
    for (i = 0; i < 5; i++) {
        n += D_801506A0[i] > 0;
    }
    idx -= D_801506A0[0] == 0;
    if (idx < 0) {
        a = 0x4A1E;
        b = 0x4A1D;
    } else {
        switch (4 - n + idx) {
        case 0:
            a = 0x4A1E;
            b = 0x4A1D;
            break;
        case 1:
            a = 0x4A20;
            b = 0x4A1F;
            break;
        case 2:
            a = 0x4A12;
            b = 0x4A11;
            break;
        case 3:
            a = 0x4A22;
            b = 0x4A21;
            break;
        default:
            a = 0x4A12;
            b = 0x4A19;
            break;
        }
    }
    func_801390A8_ovl5(2, arg0, 0, 0, 0x90, 0x10, a, b, -1, -1, 0);
    func_801409D4_ovl5(2, arg0, 0xA, 0, 0, 0);
    func_8013AB54_ovl5(2, arg0 + 6, 0, -1, 10, 12, rec.name, 0x85, arg0, -1);
    func_801409D4_ovl5(2, arg0 + 6, 0xA, -100, 0, 0);
    return func_800D9AB0_ovl1(6, group, item) == 1;
}
