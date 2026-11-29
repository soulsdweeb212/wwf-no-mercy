#include "common.h"

typedef struct {
    u8 p0[4];
    s32 state;
    u8 p1[4];
    u16 a;
    u8 pa[2];
    u16 b;
    u8 p2[0x12];
    s32 mode;
    u8 p3[0x20];
    s32 n48;
    u8 p4[0x14];
    f32 f60;
    u8 p5[0x1C];
    u8 b80;
    u8 p6;
    u16 u82;
} Obj;
typedef struct {
    u8 p[0x14];
    s32 v14;
    u8 q[0x86];
    s16 i9E;
    u8 r[0x4F];
    u8 bEF;
} Ply;
extern Obj *D_8015A6F0;
extern Ply *D_8016B8E8;
extern s8 D_8016B718[];
extern s32 D_800A9950;
extern double D_8014FCE8;
int func_800FE7C8(int, int, int);
void func_800FCEB4(int);
int func_8012E040(int);
void func_800F2968(int);

void func_800FEC98(void) {
    Obj *o = D_8015A6F0;
    int x;
    switch (o->state) {
    case 0:
        o->a = 0x4000;
        o->state++;
        break;
    case 1:
        if (o->mode != 8) goto err;
        if (o->u82 & 0x80) {
            o->b = 0x4000;
        } else if (D_8016B718[D_8016B8E8->i9E] == 0) {
            if (D_8016B8E8->bEF & 1) {
                if (D_800A9950 & 0x2000) {
                    o->a = 0x10;
                } else {
                    o->a = 0x4000;
                }
                goto done;
            } else {
                x = 2;
                if (!(o->b80 & 2)) goto one;
                goto call;
            }
        } else {
            one:
            x = 1;
            call:
            D_8015A6F0->b = func_800FE7C8(x, 1, 0);
        }
        done:
        D_8015A6F0->a = D_8015A6F0->b;
        D_8015A6F0->state++;
        break;
    case 2:
        if (o->mode != 1) {
            if (o->mode != 8) goto err;
            if (D_8016B8E8->v14 == 0x22) {
                o->a = o->b;
            }
        } else {
            if (o->n48 >= 0x13) goto err;
            if (o->n48 < 0x11) goto err;
            if (D_8014FCE8 < o->f60 && func_8012E040(0x1F4)) {
                func_800F2968(1);
            }
        }
        break;
    }
    return;
err:
    func_800FCEB4(0);
}
