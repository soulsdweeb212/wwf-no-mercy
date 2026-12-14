#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Move;

typedef struct {
    s32 unk0;
    u8 pad4[4];
    s32 unk8;
    u8 padC[8];
    s32 unk14;
    s32 state;
    u8 pad1C[0x84 - 0x1C];
    u16 unk84;
    u8 pad86[0x9E - 0x86];
    s16 unk9E;
    u8 padA0[4];
    s16 unkA4;
    u8 padA6[0x2E4 - 0xA6];
    SLOT_OF(Move) move;
    u8 pad2E8[8];
    u8 unk2F0;
    u8 unk2F1;
    u8 pad2F2[0x358 - 0x2F2];
} Man;

typedef struct {
    u8 pad0[0x20];
    u16 held;
    u16 pressed;
    u8 pad24[8];
    SLOT_OF(Man) man;
} Task;

extern Man D_80159990[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
s32 func_8012BF50(Man *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(Man *, f32);
void func_8012C928(Man *, f32, s32, s32);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_800E7498(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->man);
    Man *other;
    s32 id;
    s32 c;
    s32 n;

    man->unk84 &= ~1;
    switch (man->state) {
    case 0:
        id = 0x2EC7;
        if (SLOT_PTR(Move, SLOT_PTR(Man, arg0->man)->move)->unk34 & 0x400000) {
            c = arg0->held & 0xF00;
        } else {
            c = SLOT_PTR(Move, SLOT_PTR(Man, arg0->man)->move)->unk34 & 0x100000;
        }
        if (c != 0) {
            id = 0x2EC8;
        }
        func_8012F848(man, id, 3);
        man->state++;
        break;
    case 1:
        if (man->unkA4 >= man->unk2F0 && man->unkA4 <= man->unk2F1) {
            man->unk84 |= 1;
            n = func_8012BF50(man, 0, -1);
            if (n != -1) {
                if (n < 4) {
                    other = &D_80159990[n];
                    if (other->unk14 != 4) {
                        if (other->unk14 == 3 && other->state == 2) {
                            other->unk8 = man->unk9E;
                            other->unk0 = man->unk9E;
                            func_800EB6D4(other, 0x1E);
                            man->state++;
                        }
                    }
                }
            }
        }
        /* fallthrough */
    case 2:
        if (man->unkA4 > man->unk2F1) {
            func_8012C00C(man, 4.0f);
        }
        func_8012C928(man, 2.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0);
        break;
    }
}
