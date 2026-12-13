#include "common.h"

typedef struct {
    s32 type;
    s32 state;
    u8 pad8[4];
    s16 s0C;
    s16 s0E;
    u8 pad10[0x10];
    s32 p20;
    s32 f24;
    u8 pad28[0x20];
    s32 f48;
    u8 pad4C[8];
    s16 s54;
    u8 pad56[10];
    f32 f60;
} St;
typedef struct { u8 pad[0x82]; u16 s82; } St2;
extern St *D_8015A6F0;
extern St2 *D_80159618;
extern u32 D_800A9950;
extern u8 D_80162A80;
extern s32 D_8016B594;
extern u8 D_80159674[];
extern f64 D_801500A8, D_801500B0, D_801500B8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
f32 func_800FD5FC(s16, void *);
#endif
s16 func_800FD934(void);
void func_800FCEB4(s32);
s32 func_8012E040(s32);

void func_80103310(void) {
    f32 f;
    if (D_8015A6F0->type == 0x24 && (D_800A9950 & 0x400)) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->state) {
    case 0:
        if (D_8015A6F0->type == 0x24 && (D_80162A80 & 1) && D_8016B594 < 4) {
            func_800FCEB4(0);
            return;
        }
        f = func_800FD5FC(D_8015A6F0->s54, D_80159674);
        if (D_8015A6F0->type == 0x24 && (D_80159618->s82 & 1)) f = 0.0f;
        if (f < D_801500A8) {
            D_8015A6F0->s0E = 8;
            D_8015A6F0->s0C = func_800FD934();
            D_8015A6F0->state = 2;
        } else {
            D_8015A6F0->s0C = 4;
            D_8015A6F0->state = 1;
        }
        break;
    case 1:
        switch (D_8015A6F0->f24) {
        case 2:
            D_8015A6F0->s0C = 4;
            break;
        case 0x31:
            if (D_8015A6F0->f60 < D_801500B0) {
                if (D_8015A6F0->f48 == 0xB || D_8015A6F0->f48 == 8) {
                    if (func_8012E040(D_8015A6F0->p20)) {
                        D_8015A6F0->state = 4;
                    } else {
                        D_8015A6F0->state = 5;
                    }
                }
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            return;
        default:
            func_800FCEB4(0);
            return;
        }
        break;
    case 2:
        D_8015A6F0->s0E = 8;
        D_8015A6F0->s0C = func_800FD934();
        if (D_8015A6F0->f24 != 1) {
            if (D_8015A6F0->f24 != 0x31) {
                func_800FCEB4(0);
                return;
            }
            D_8015A6F0->state++;
        } else if (!(D_80159618->s82 & 1)) {
            break;
        } else {
            func_800FCEB4(0);
            return;
        }
        break;
    case 3:
        if (D_8015A6F0->f24 != 0x31) {
            func_800FCEB4(0);
            return;
        }
        D_8015A6F0->s0C = 8;
        if (D_8015A6F0->f60 < D_801500B8) {
            if (D_8015A6F0->f48 == 0xB || D_8015A6F0->f48 == 8) {
                if (func_8012E040(D_8015A6F0->p20)) {
                    D_8015A6F0->state = 4;
                } else {
                    D_8015A6F0->state = 5;
                }
            }
        }
        break;
    case 4:
        if (D_8015A6F0->f24 != 0x31) {
            func_800FCEB4(0);
            return;
        }
        if (D_8015A6F0->f48 == 0xB) D_8015A6F0->s0C = 0x20;
        if (D_8015A6F0->f48 == 8) D_8015A6F0->s0C = 0x10;
        break;
    case 5:
        if (D_8015A6F0->f24 != 0x31) {
            func_800FCEB4(0);
            return;
        }
        break;
    }
}
