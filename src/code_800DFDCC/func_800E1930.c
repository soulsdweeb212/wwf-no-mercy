#include "common.h"

extern u8 D_80144820[];

s32 func_800E161C(u8 c) {
    u8 *p = D_80144820;
    u8 i = 0;
    do {
        if (*p++ == c) return i;
        i++;
    } while (*p != 0);
    return 0;
}

typedef struct { s32 a; s32 b; } P8;
extern P8 D_80155B30[];
extern u8 D_801578C0[];
void bcopy(void *, s32, s32);
void func_800E1830(s16);

void func_800E1930(s16 arg0) {
    bcopy(D_801578C0, D_80155B30[arg0].a, 0x410);
    func_800E1830(arg0);
}

extern s8 D_800A9462;
extern s16 D_80154622;
extern s16 D_80154628[];
extern s32 *D_80153A9C[];
extern s32 *D_80153C54[];

void func_800E0F14(void) {
    s16 *p;
    s32 *q;
    s32 v;
    u32 i;
    s32 off;
    s32 lim = 10;
    if (D_800A9462 == 2) lim = 20;
    if (D_80154622 < lim) {
        i = 0;
        off = 0;
        p = D_80154628;
        do {
            *p = -1;
            q = *(s32 **)((u8 *)D_80153A9C + off);
            v = *q;
            if (!(v & 0x80)) {
                *q = v | 0x80;
                q = *(s32 **)((u8 *)D_80153C54 + off);
                *q |= 0x80;
            }
            off += 0xDC;
            i++;
            p++;
        } while (i < 2);
    }
    D_80154622 = 0;
}

void func_800030D8(void);
void func_8000FFE4(void *);
void func_80011EE0(void);
void func_80014678(s16);
void func_800182C0(void);
void func_8001B39C(void);
void func_80024AE4(void);
void func_80025B4C(void);
void func_800DBD10(void);
void func_800DE6EC(void);
extern s16 D_80047EB0;
extern u8 D_800A10CC[];
extern u8 D_80158F18[];
extern u16 D_8016B920[];

void func_800E2110(void) {
    u32 i;
    u16 *p = D_8016B920;
    func_800030D8();
    for (i = 0; i < 4; i++) {
        func_80014678(i);
        D_800A10CC[i] = 0;
        p++;
    }
    func_80024AE4();
    func_80025B4C();
    func_8000FFE4(D_80158F18);
    func_800182C0();
    func_8001B39C();
    func_80011EE0();
    func_800DE6EC();
    func_800DBD10();
    D_80047EB0 = 0;
}
