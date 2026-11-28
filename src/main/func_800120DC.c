#include "common.h"

typedef struct { s32 pad0; s32 pad4; char *buf; u16 max; u16 cur; } Pool;
extern char D_80069F38[];
extern char D_80069F78[];
extern s32 D_80069F30[];
extern s32 D_80069F34[];
f32 func_80013F00(s16);
void func_80038A00(void *, f32, f32, f32);
void func_80003BD0(s32 *, s32);
void func_80011340(s16, s32);
void func_80036CD0(void *, s32, s32);
void func_80012B24(s16);
s32 func_800007D4(s32);

typedef struct {
    char pad[0x22];
    u8 f22;
    u8 f23;
    char pad2[0x10];
    s16 f24;
} Dummy;

void func_800120DC(s16 a) {
    f32 f = func_80013F00(a);
    func_80038A00(D_80069F38 + a * 192, f, f, f);
}

extern char D_80069F00[];
#define B(a) (D_80069F00 + (a) * 192)

void func_80012A8C(s16 a, s16 b) {
    s32 sp[4];
    func_80003BD0(sp, (u16)b);
    *(s32 *)(B(a) + 0x30) = sp[0] + 4;
    *(s32 *)(B(a) + 0x34) = sp[2] - 4;
    func_80011340(a, 1);
    *(s16 *)(B(a) + 0x24) = b;
    func_80012B24(a);
}

void func_80012B24(s16 a) {
    s32 t;
    if (*(s32 *)(B(a) + 0x34) != 0) {
        func_80011340(a, 0);
        return;
    }
    if (*(u8 *)(B(a) + 0x23) != 0) {
        t = *(u8 *)(B(a) + 0x22) ^ 1;
        func_80036CD0(D_80069F78 + a * 192 + t * 24, 0, 1);
        *(u8 *)(B(a) + 0x22) = t;
        *(u8 *)(B(a) + 0x23) = 0;
    }
}

char *func_800109E8(Pool *p, s32 n) {
    char *r;
    if (p != NULL) {
        r = p->buf + p->cur * 8;
        p->cur += n;
        if (p->max < p->cur) r = NULL;
    } else {
        r = (char *)func_800007D4((u16)n << 3);
    }
    return r;
}
