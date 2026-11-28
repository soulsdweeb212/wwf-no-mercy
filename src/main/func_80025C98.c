#include "common.h"

typedef struct { int flags; char p4[0x20]; f32 f24; } Sub;
typedef struct { void *f0; char p4[0x10]; Sub *f14; char p18[0xC4]; } Ent;
extern Ent D_80088278[];
extern char D_80091F54[];
extern s8 D_8008826F[];
extern u8 D_80088270[];
extern char D_80088678[], D_800886B8[], D_80088708[], D_800885E8[];
extern u16 D_80052CEC[], D_80052D00[];
extern s16 func_80013FBC(s16, void *);
extern void func_8000D514(void *, void *, s16);
extern void func_8000D610(void *);
extern void func_8000D688(void *, s16, s16);
extern void func_8000DD30(void *);
extern void func_8000DEC4(void *, void *, void *, void *);
extern void func_8001092C(void *);

void func_80025C98(s16 a, s16 b, s16 c) {
    Ent *e = &D_80088278[a];
    s16 s7 = b;
    char *s4, *s0, *s1;
    char *t;
    u16 s3, s2;
    Sub *p;
    if ((u16)c >= 9) s7 = -1;
    if (s7 == -1) {
        e->f14->flags |= 0x80;
        e->f0 = 0;
        D_8008826F[a * 2] = -1;
        return;
    }
    e->f14->flags &= ~0x80;
    t = D_80091F54 + s7 * 0x1810;
    p = e->f14;
    e->f0 = t;
    p->f24 = -12.0f;
    s3 = D_80052D00[func_80013FBC(s7, p)];
    s4 = D_80088678 + a * 16;
    s2 = D_80052CEC[c];
    func_8000D610(s4);
    s0 = D_800886B8 + a * 20;
    func_8000DD30(s0);
    s1 = D_80088708 + a * 16;
    func_8001092C(s1);
    func_8000D514(s4, s1, s3);
    func_8000D688(s0, s2 + 1, s2);
    func_8000DEC4(D_800885E8 + a * 36, e, s4, s0);
    D_8008826F[a * 2] = s7;
    D_80088270[a * 2] = 3;
}
