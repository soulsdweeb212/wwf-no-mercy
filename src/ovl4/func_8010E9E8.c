#include "common.h"

typedef struct {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x6A];
    u16 unk86;
    char pad88[2];
    u16 unk8A;
    u16 unk8C;
    char pad8E[6];
    u16 unk94;
    char pad96[0xC];
    s16 unkA2;
    char padA4[0x10];
    s16 unkB4;
    char padB6[0x16];
    s16 unkCC;
    char padCE[0x16];
    u8 unkE4;
    char padE5[7];
    u8 unkEC;
} T;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    char pad18[0xA];
    u16 unk22;
    char pad24[8];
    SLOT_OF(T) unk2C;
    SLOT_OF(void) unk30;
} A;
extern u8 D_8016B599;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010EEE8 */
s32 func_8010EEE8(T *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 and func_8012F848 */
void func_8012F848(T *, s32, s32);
s32 func_800EBA84(T *, s32, s32, s32);
#endif
void func_800EC880(T *, s32);
void func_800EC8EC(T *, T *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(void *, T *);
#endif
void func_800EB948(T *, s32);
s32 func_8011241C(T *, s32, s32);
void func_80132C30(T *, s32, s32);
s32 func_80132E24(T *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C928(T *, f32, s32, s32);
void func_8012C00C(T *, f32);
#endif
void func_8012F660(A *, s32);

#define ANIM(t, a, b) ((((t)->unk8A & 1) ? (a) : 0) | (b))

void func_8010E9E8(A *arg0) {
    T *t = SLOT_PTR(T, arg0->unk2C);
    s32 r;

    switch (t->unk18) {
    case 0:
        r = func_8010EEE8(t, t->unkCC, 0);
        func_8012F848(t, ANIM(t, 0x2F13, 0x2F12), 2);
        if (func_800EBA84(t, r, 0x155, 0) != 0) {
            if (!(t->unk8A & 1) && (t->unk86 & 0x40)) {
                func_8012F848(t, 0x2F1C, 2);
                t->unk18 = 6;
            } else {
                func_8012F848(t, ANIM(t, 0x2F15, 0x2F14), 2);
                t->unk18++;
            }
        }
        break;
    case 1:
        t->unkEC |= 1;
        if (t->unkA2 <= 0) {
            func_800EC880(t, 0xD);
            func_800EC8EC(t, t);
            func_80112074(SLOT_PTR(void, arg0->unk30), t);
            func_800EB948(t, 2);
        }
        break;
    case 2:
        t->unkB4 = func_8011241C(t, 0, 2);
        t->unkE4 = 0;
        func_80132C30(t, 0, 0);
        t->unk18++;
    case 3:
        func_8010EEE8(t, t->unkCC, 1);
        func_8012F848(t, ANIM(t, 0x2F19, 0x2F18), 0);
        t->unkE4++;
        t->unk18++;
    case 4:
        t->unkEC |= 5;
        if ((D_8016B599 & 0x40) && (t->unk94 & 4)) {
            func_8012F848(t, ANIM(t, 0x2F1B, 0x2F1A), 2);
            t->unk18++;
        } else if (func_80132E24(t, arg0->unk22)) {
            if (arg0->unk14 != 0) {
                t->unkB4 = 0;
            } else {
                func_8012F848(t, ANIM(t, 0x2F1B, 0x2F1A), 0);
                t->unk18++;
            }
        }
        break;
    case 5:
        t->unkEC |= 3;
        func_8012C928(t, 2.0f, 0, 2);
        func_8012F660(arg0, 0);
        break;
    case 6:
        t->unk8C |= 0x40;
        func_8012C00C(t, 4.0f);
        func_8012F660(arg0, 0x200);
        break;
    }
}
