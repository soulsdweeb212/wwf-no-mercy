#include "common.h"

typedef struct A {
    s32 id;
    s32 state;
    u8 pad8[0xB];
    s8 unk13;
    u8 pad14[4];
    s32 timer;
    u8 pad1C[8];
    s32 unk24;
    u8 pad28[0x2E];
    s16 unk56;
} A;
typedef struct B {
    u8 pad[0x14];
    s32 unk14;
} B;
typedef struct C {
    u8 pad[0xEE];
    u8 flags;
} C;
extern A *D_8015A6F0;
extern B *D_80159618;
extern C *D_8016B8E8;
extern s8 D_8016B9CE;
void func_800FCEB4(s32);
void func_8010A084(A *);

void func_80104CDC(void) {
    switch (D_8015A6F0->state) {
    case 0:
        D_8015A6F0->timer = 0;
        if (D_8015A6F0->id == 0x31 && ((D_8016B8E8->flags & 6) || D_8016B9CE == 2)) {
            func_800FCEB4(0);
            return;
        }
        if (D_8015A6F0->id == 0x32) {
            if (!(D_8016B8E8->flags & 2)) {
                func_800FCEB4(0);
                return;
            }
            D_8015A6F0->unk13 = 0x50;
        } else {
            func_8010A084(D_8015A6F0);
        }
        D_8015A6F0->state++;
        break;
    case 1:
        if (D_8015A6F0->id == 0x32) {
            if (++D_8015A6F0->timer >= 0x3D) func_800FCEB4(0);
        }
        if (D_8015A6F0->unk56 != D_80159618->unk14) func_800FCEB4(0);
        if (D_8015A6F0->unk24 != 0x2B) func_800FCEB4(0);
        break;
    }
}
