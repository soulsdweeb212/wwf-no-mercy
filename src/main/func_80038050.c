#include "common.h"

typedef struct { u8 pad[0xC]; s32 f0C; } Q;
typedef struct { u8 pad[2]; u16 f2; u8 pad2[0xC]; s32 f10; s32 f14; } R;
extern u16 D_8008E740;
extern u32 D_80091C80;
extern s32 D_8009FDEC;
extern u64 D_800A1120;
s32 func_80036CD0(s32, u16 **, s32);
s32 func_80036E00(s32, s32, s32);
void func_80037AA4(void);
void func_800384B0(void);
u32 osGetCount(void);
R *func_8003E710(void);
void func_80038050(Q *arg0) {
    u16 *sp10;
    R *r;
    u32 d, t;
    s32 flag;
    Q *q;
    sp10 = 0;
    D_8008E740 = func_8003E710()->f2;
    flag = 0;
    if (D_8008E740 == 0) D_8008E740 = 1;
    q = arg0;
    while (1) {
        func_80036CD0(q->f0C, &sp10, 1);
        switch (*sp10) {
        case 0xD:
            func_800384B0();
            D_8008E740 -= 1;
            if (D_8008E740 == 0) {
                r = func_8003E710();
                if (r->f10 != 0) func_80036E00(r->f10, r->f14, 0);
                D_8008E740 = r->f2;
            }
            D_8009FDEC += 1;
            if (flag) {
                flag = 0;
                d = osGetCount();
                D_800A1120 = d;
            }
            d = D_80091C80;
            t = osGetCount();
            D_80091C80 = t;
            d = t - d;
            D_800A1120 += d;
            break;
        case 0xE:
            func_80037AA4();
            break;
        }
    }
}
