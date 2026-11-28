#include "common.h"

extern void func_80007F94(s32, u8 *);
extern u8 *D_80047EA4;
extern u8 D_800477E8[];
extern u8 D_800477E4[];
typedef struct { u16 *p; s32 pad[3]; } E80047124;
extern E80047124 D_80047124[];

s32 func_8000AE78();

void func_8000AFD4(s32 a, s32 i) {
    func_80007F94(a, D_80047EA4 + ((u16 *)D_80047EA4)[i]);
}

s32 func_8000AF68(void) {
    s32 c = func_8000AE78();
    s32 i = 0;
    u8 *p = D_800477E8;
    while (*p != 0) {
        if (c == *p++) return i + 1;
        i++;
    }
    return 0;
}

s32 func_8000AF08(void) {
    s32 c = func_8000AE78();
    u8 *p = D_800477E4;
    while (*p != 0) {
        if (c == p[0]) return p[1] + 1;
        p += 2;
    }
    return 0;
}

s32 func_8000AE78(s32 a) {
    s32 i;
    if ((a & 0xF00) == 0xB00) {
        return a - 0xAAD;
    }
    for (i = 0; i < 0x54; i++) {
        if (*D_80047124[i].p == a) return i;
    }
    return 0;
}
