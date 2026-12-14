#include "common.h"

typedef struct W {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x6E];
    u16 unk8A;
} W;
typedef struct A {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(W) unk2C;
} A;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(W *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80130878 */
s32 func_80130878(W *, s32);
void func_8012F848(W *, s32, s32);
#endif
s32 func_8012069C(W *, s32, s32);
void func_80121330(W *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(W *, f32);
void func_8012C928(W *, f32, s32, s32);
#endif
void func_8012F660(A *, s32);

void func_80123058(A *arg0) {
    s32 anim;
    s32 slot;
    s32 res;
    s32 mask;
    f32 speed;

    switch (SLOT_PTR(W, arg0->unk2C)->unk18) {
        case 0:
            switch (SLOT_PTR(W, arg0->unk2C)->unk14) {
                case 31:
                    anim = 0xDA;
                    break;
                case 32:
                    anim = 0xDB;
                    break;
                case 33:
                    anim = (SLOT_PTR(W, arg0->unk2C)->unk8A & 4) ? 0xDD : 0xDC;
                    break;
            }
            func_800EC698(SLOT_PTR(void, arg0->unk2C), arg0->unk0, anim);
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(void, arg0->unk2C), 0), 2);
            SLOT_PTR(W, arg0->unk2C)->unk18++;
        case 1:
            D_80162A7C &= ~D_8014DB60[arg0->unk0];
            switch (SLOT_PTR(W, arg0->unk2C)->unk14) {
                case 31:
                    slot = 0x11;
                    break;
                case 32:
                    slot = 0x13;
                    break;
                case 33:
                    slot = 0x12;
                    break;
            }
            res = func_8012069C(SLOT_PTR(W, arg0->unk2C), 0, slot);
            if (res != -1) {
                SLOT_PTR(W, arg0->unk2C)->unk18++;
                switch (SLOT_PTR(W, arg0->unk2C)->unk14) {
                    case 31:
                        mask = 0x20;
                        break;
                    case 32:
                        mask = 0x40;
                        break;
                    case 33:
                        mask = 0x80;
                        break;
                }
                func_80121330(SLOT_PTR(W, arg0->unk2C), res, mask);
            }
        case 2:
            speed = 2.0f;
            func_8012C00C(SLOT_PTR(void, arg0->unk2C), speed);
            func_8012C928(SLOT_PTR(void, arg0->unk2C), speed, 0, 0xE);
            func_8012F660(arg0, 0);
            break;
    }
}
