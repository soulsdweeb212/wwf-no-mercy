#include "common.h"

typedef struct { s16 a; s8 b; s8 c; s8 d; } Ent;
extern u16 D_800477FC[];
extern u8 D_8004795C[];
extern Ent *D_80104D28;
extern u8 *D_80105818;
extern s16 *D_80106520;
extern u16 *D_8010665C;
void func_80005EFC(s32, Ent *, s32, s16 *);
void bzero(void *, s32);
s16 func_800E74B8(u8, s16);
void func_800E76D0(s32, s32);
void func_800E7B54(u8 *, u8 *);
s32 func_800E7BF8(s32, u8 *);

s32 func_8000ABC8(s32 arg0, s32 arg1, s32 arg2) {
    u8 *p;
    Ent *e;

    bzero(D_80104D28, 0x6D8);
    bzero(D_80106520, 0x37);
    func_80005EFC(arg0, D_80104D28, arg0 + 0xB8, D_80106520);
    if (arg1 != 0) {
        return D_80106520[arg2];
    }
    func_800E76D0(0, 0);
    bzero(D_8010665C, 0x160);
    p = D_8004795C;
    do {
        e = &D_80104D28[D_800477FC[*p]];
        D_8010665C[*p] = func_800E74B8(*p, e->a);
        if (e->b != 0) {
            D_8010665C[*p] |= 0x2000;
        }
        if (e->c != 0) {
            D_8010665C[*p] |= 0x4000;
        }
        if (e->d != 0) {
            D_8010665C[*p] |= 0x8000;
        }
        p++;
    } while (*p != 0);
    bzero(D_80105818, 0x248);
    func_800E7B54(D_8004795C, D_80105818);
    return func_800E7BF8(arg2, D_80105818);
}
