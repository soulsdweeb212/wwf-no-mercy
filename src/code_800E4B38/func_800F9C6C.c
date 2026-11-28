#include "common.h"

s32 func_800F9C9C();
s32 func_800FCEB4(s32);
s32 func_80142CB4(void *, void *);

s32 func_800F9C6C(void) {
    if (func_800F9C9C() == 0) {
        func_800FCEB4(0x13);
        return 1;
    }
    return 0;
}

typedef struct { u8 pad0[0x38]; u32 f38; u16 f3C; } B2E4;
typedef struct { u8 pad[0xEE]; u8 fEE; u8 pad2[0x2E4-0xEF]; B2E4 *f2E4; } B8E8;
typedef struct { u8 pad[0x48]; s32 f48; s16 f50; u8 pad2[0x82-0x52]; u16 f82; } A6F0;
extern A6F0 *D_8015A6F0;
extern B8E8 *D_8016B8E8;

s32 func_800FAB0C(void) {
    A6F0 *a = D_8015A6F0;
    if (a->f82 & 9) {
        if (a->f48 == 0x10 && a->f50 >= 0x1F) {
            if (((D_8016B8E8->fEE & 4) && (D_8016B8E8->f2E4->f3C & 0x800)) || (D_8016B8E8->f2E4->f38 & 0x20000)) {
                func_800FCEB4(0x43);
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

typedef struct { s16 v; u8 flag; u8 pad; } E4;
s32 func_800FAFDC(s32 n, s32 *a, s32 *b, E4 *e) {
    s32 i = 0;
    s32 cnt = 0;
    if (n > 0) {
        do {
            if (e->flag & 1) {
                cnt++;
                *a++ = e->v;
            } else {
                *b++ = e->v;
            }
            i++;
            e++;
        } while (i < n);
    }
    return cnt;
}

extern f64 D_8014F840;
extern u8 *D_8016B8E8x;
s32 func_800FCAFC(void) {
    struct { s32 a; f32 b; u8 pad[0x48]; } s;
    func_80142CB4((u8 *)D_8016B8E8 + 0xFC, &s);
    if (s.a != -1) {
        if (s.b < D_8014F840) {
            return s.a != 6;
        }
    }
    return 0;
}
