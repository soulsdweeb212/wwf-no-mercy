#include "common.h"

typedef struct {
    u8 p0[4];
    s32 state;
    u8 p1[4];
    u16 a;
    u8 p2[0x12];
    s32 w20;
    s32 mode;
    u8 p3[0x20];
    s32 n48;
    u8 p4[0x14];
    f32 f60;
    u8 p5[4];
    f32 f68;
    u8 p6[0x16];
    u16 u82;
} Obj;
typedef struct { u8 p[0x18]; s32 v18; } Ply;
typedef struct { u8 p[0x80]; u16 u80; } Q;
extern Obj *D_8015A6F0;
extern Ply *D_8016B8E8;
extern Q *D_80159618;
extern double D_8014FC50;
extern double D_8014FC58;
void func_800FCEB4(int);
int func_8012E040(int);
int func_8012DFF4(void);

void func_800FDCD8(void) {
    Obj *o = D_8015A6F0;
    int r;
    switch (o->state) {
    case 0:
        if (o->n48 != 0xF && (o->u82 & 0x101)) {
            o->a = 4;
            o->state++;
            return;
        }
        func_800FCEB4(0);
        return;
    case 1:
        switch (o->mode) {
        case 2:
            if (D_8016B8E8->v18 != o->mode) return;
            if (o->f60 < D_8014FC50 && func_8012E040(o->w20)) {
                switch (D_8015A6F0->n48) {
                case 8:
                case 0xB:
                    D_8015A6F0->a = 0x20;
                    return;
                }
            }
            o = D_8015A6F0;
            if (o->f68 < D_8014FC58) {
                if ((D_80159618->u80 & 3) || o->n48 == 0xF) {
                    if (!func_8012E040(o->w20)) {
                        func_800FCEB4(0x77);
                        return;
                    }
                    r = func_8012DFF4();
                    if (r < 0xC8) {
                        D_8015A6F0->a = 0x10;
                        return;
                    }
                    if (r < 0x258) {
                        D_8015A6F0->a = 0x20;
                        return;
                    }
                    func_800FCEB4(0x77);
                    return;
                } else {
                    o->a = 0x8000;
                }
            }
            return;
        case 4:
            func_800FCEB4(0x77);
            return;
        case 5:
        case 0xB:
            return;
        default:
            func_800FCEB4(0);
            return;
        }
    }
}
