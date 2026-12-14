#include "common.h"

typedef struct {
    char p0[4]; s32 f4; char p8[4]; u16 hC; u16 hE; u16 h10; char p12[6]; s32 f18; char p1C[8]; s32 f24; char p28[0x1A]; s16 h42; char p44[4]; s32 f48; char p4C[8]; s16 h54; char p56[0x12]; f32 f68; char p6C[0x10]; f32 f7C;
} S;
typedef struct { char p0[0x98]; u16 h98; } E;
void func_800FCEB4(s32);
u16 func_800FD934(void);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(void *, void *);
#endif
extern s32 D_8014D1E8[];
extern u16 D_8014D218[];
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#else
extern f32 D_80159674;
extern f32 D_8015967C;
#endif
extern S *D_8015A6F0;
extern E *D_8016B8E8;
#ifdef TARGET_PC
/* PC: D_8016B9C8 is inside the object at D_8016B9C0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_8016B9C0[3];
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_8016B9C0;
extern f32 D_8016B9C8;
#endif

void func_80108B38(void) {
    S *p;
    S *q;
    S *r;
    u16 x;
    u16 y;
    u16 z;

    p = D_8015A6F0;
    switch (p->f4) {
    case 0:
        p->f18 = 0;
        x = D_8014D218[p->h54];
        p->f4++;
        p->h10 = x;
        p->hC = x;
        break;
    case 1:
        if (p->f48 != 0xF) {
            func_800FCEB4(0);
            return;
        }
        switch (p->f24) {
        case 1:
            if (D_8016B8E8->h98) {
                if (!(D_8016B8E8->h98 & p->h10)) {
                    func_800FCEB4(0);
            return;
                }
                p->f4 = 2;
                break;
            }
            if (p->f68 < p->f7C && p->h10 == func_800FD934()) {
                D_8015A6F0->hE = 4;
                D_8015A6F0->hC = D_8015A6F0->h10 | 4;
                break;
            }
            D_8015A6F0->hC = D_8015A6F0->h10;
            break;
        case 0x2A:
            p->hC = p->h10;
            break;
        default:
            func_800FCEB4(0);
            return;
        }
        break;
    case 2:
        switch (p->f24) {
        case 1:
            if (p->f48 != 0xF) {
                func_800FCEB4(0);
            return;
            }
            if (func_8012E0DC(func_8012E294(func_8012EA9C(&D_80159674, &D_8016B9C0), D_8014D1E8[D_8015A6F0->h42])) < 0x155) {
                r = D_8015A6F0;
                z = D_8014D218[r->h42];
                r->hE = 0x8000;
                r->hC = z;
                break;
            }
            if (D_8016B8E8->h98) {
                q = D_8015A6F0;
                q->f18++;
                if (q->f18 >= 0x10) {
                    y = D_8014D218[q->h42];
                    q->hE = 0x8000;
                    q->hC = y;
                    break;
                }
            }
            if (D_8015A6F0->h42 & 1) {
                if (D_8015967C > D_8016B9C8) {
                    D_8015A6F0->hC = 0x400;
                } else {
                    D_8015A6F0->hC = 0x800;
                }
            } else {
                if (D_80159674 > D_8016B9C0) {
                    D_8015A6F0->hC = 0x200;
                } else {
                    D_8015A6F0->hC = 0x100;
                }
            }
            break;
        case 0x1B:
            p->f4 = 3;
            break;
        default:
            func_800FCEB4(0);
            return;
        }
        break;
    case 3:
        if (p->f24 != 0x1B) {
            func_800FCEB4(0);
        }
        break;
    }
}
