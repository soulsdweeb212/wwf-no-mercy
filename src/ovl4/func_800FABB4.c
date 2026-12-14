#include "common.h"

typedef struct Q { u8 pad[0x82]; u16 f82; } Q;
typedef struct E { u8 pad[16]; } E;
extern Q *D_80159618;
extern E D_8016B300[];
#ifdef TARGET_PC
/* PC: D_801594E8 is inside the object at D_801594E0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_801594E0[];
#define D_801594E8 ((s16 *)(D_801594E0 + 0x8))
#else
extern s16 D_801594E8[];
#endif
extern s32 func_800F6524(void);
extern s32 func_800F6B20(s32);
extern void func_800FCEB4(s32);
extern s32 func_800FAFDC(s32, s32 *, s32 *, void *);
extern s32 func_8012DFF4(void);
extern s32 func_8012E040(s32);

s32 func_800FABB4(s32 arg0) {
    s32 a[4];
    s32 b[4];
    s32 n;
    s32 m;
    s32 i;
    n = *(s16 *)((u8 *)D_801594E8 + arg0 * 12);
    if (D_80159618->f82 & 4) {
        if (n == 0) return 0;
        m = func_800FAFDC(n, a, b, &D_8016B300[arg0]);
        n -= m;
        if (m != 0 && func_8012E040(0x190)) {
            i = func_8012DFF4() % m;
            switch (a[i]) {
            case 0x108: if (func_800F6524() != 0) return 1; break;
            case 0x109: if (func_800F6B20(1) != 0) return 1; break;
            case 0x10A: if (func_800F6B20(0) != 0) return 1; break;
            case 0x10C: func_800FCEB4(0x25); return 1;
            }
        }
        if (n > 0) {
            i = func_8012DFF4() % n;
            switch (b[i]) {
            case 0x108: if (func_800F6524() != 0) return 1; break;
            case 0x109: if (func_800F6B20(1) != 0) return 1; break;
            case 0x10A: if (func_800F6B20(0) != 0) return 1; break;
            case 0x10C: func_800FCEB4(0x25); return 1;
            default: return 0;
            }
        }
    }
    return 0;
}
