#include "common.h"

typedef struct E { u32 w0; s32 p4; u8 f8; u8 f9; s32 pC; s32 p10; } E;
typedef struct S { u8 pad[0x10]; s32 f10; u8 pad2[0xC]; s32 f20; u8 *f24; f32 *f28; E **f2C; } S;
extern f64 D_80055F08;
void func_80029774(void *, void *, s32);
void func_800344C0(void);
#define SX(t) (((t) & 0x80) ? ((t) & 0xFF) - 0x100 : ((t) & 0xFF))
void func_80029244(S *arg0, s32 arg1) {
    S *s = arg0;
    s32 i;
    u8 t;
    void *p;
    f32 f;
    u32 w;
    f64 k;
    s32 unused[2];
    if (s->f10 & 0x80000000) return;
    s->f10 |= 0x80000000;
    func_80029774(&s->f24, s, 3);
    func_80029774(s->f2C, s, s->f20);
    i = 0;
    if (s->f20 > 0) {
        k = D_80055F08;
        do {
            p = &s->f28[i];
            t = *(u8 *)p;
            f = SX(t);
            *(f32 *)p = f / k;
            t = s->f24[i] - 0x30;
            f = SX(t);
            *(f32 *)p += f;
            p = s->f2C[i];
            if (((E *)p)->f9 == 0) {
                w = ((E *)p)->w0;
                if ((w & 0xFF000000) != 0xFF000000) {
                    w += arg1;
                    ((E *)p)->w0 = w;
                }
                s->f2C[i]->f9 = 1;
                if (s->f2C[i]->pC != 0) s->f2C[i]->pC += (s32)arg0;
                if (s->f2C[i]->f8 == 0) s->f2C[i]->p10 += (s32)arg0;
            }
            i++;
        } while (i < s->f20);
    }
    func_800344C0();
}
