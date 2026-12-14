#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x60 - 0x1C];
    s32 unk60;
    u8 pad64[0x80 - 0x64];
    u16 unk80;
    u16 unk82;
    u8 pad84[0x94 - 0x84];
    u16 unk94;
    u8 pad96[0xB4 - 0x96];
    s16 unkB4;
    u8 padB6[0x10C - 0xB6];
    s32 unk10C;
} Man;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[8];
    u16 held;
    u16 pressed;
    u8 pad24[8];
    SLOT_OF(Man) man;
} Task;

extern s32 D_8014D1E8[];
extern u8 D_8016B599;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(Man *, f32);
void func_8012C928(Man *, f32, s32, s32);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
void func_80131E08(Task *, u16, s32);
s32 func_80132E24(Man *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132FFC */
void func_80132FFC(Man *, u16, u16, s32);
#endif

void func_800E848C(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->man);

    func_8012C00C(man, 4.0f);
    func_8012C928(man, 2.0f, 0, 2);
    switch (man->state) {
    case 0:
        man->unk80 |= 1;
        if (man->unk82 & 2) {
            func_8012F848(man, 0x310E, 0);
            man->unk10C = D_8014D1E8[man->unk60];
        } else {
            func_8012F848(man, 0x310C, 1);
        }
        man->state++;
        break;
    case 1:
        if (!(man->unk82 & 2)) {
            func_80131E08(arg0, arg0->held, 4);
            func_80132FFC(man, arg0->held, arg0->pressed, 1);
        }
        if ((D_8016B599 & 0x40) && (man->unk94 & 4)) {
            if (man->unk82 & 2) {
                func_8012F848(man, 0x310F, 0);
            } else {
                func_8012F848(man, 0x310D, 3);
            }
            man->state++;
        } else if (func_80132E24(man, arg0->pressed)) {
            if (arg0->unk14 != 0) {
                man->unkB4 = 0;
            } else {
                if (man->unk82 & 2) {
                    func_8012F848(man, 0x310F, 0);
                } else {
                    func_8012F848(man, 0x310D, 3);
                }
                man->state++;
            }
        }
        break;
    case 2:
        if (!(man->unk82 & 2)) {
            func_80132FFC(man, arg0->held, arg0->pressed, 1);
        }
        func_8012F660(arg0, 0);
        break;
    }
}
