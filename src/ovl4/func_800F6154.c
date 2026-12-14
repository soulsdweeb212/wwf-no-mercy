#include "common.h"

typedef struct { s8 a, b, c; } T3;
typedef struct {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x10];
    u16 unk94;
    char pad96[8];
    s16 unk9E;
    char padA0[0x49];
    u8 unkE9;
    char padEA[4];
    u8 unkEE;
} En;
extern struct { char pad[6]; s8 unk6; } D_800A945C;
extern s32 D_800A9950;
extern T3 D_80145210[], D_80145554[], D_80145564[];
extern s16 D_8014526C[], D_80145278[];
extern f64 D_8014F060, D_8014F068;
extern s32 D_80159628;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern En *D_8015A6F0;
extern s32 D_8016B594;
extern En *D_8016B8E8;
extern s8 D_8016B9E0;
void func_800FCEB4(s32);
s32 func_8012E040(s32);

s32 func_800F6154(void) {
    s32 a;
    s32 n;
    s32 k;
    s32 r;
    T3 *t;
    T3 *u;

    if (!(D_8016B8E8->unkE9 & 0x10)) {
        return 0;
    }
    if (D_80159628 >= 0xA) {
        return 0;
    }
    if (!(D_8016B8E8->unk82 & 4)) {
        return 0;
    }
    if (D_8016B8E8->unk94 & 1) {
        return 0;
    }
    switch (D_800A945C.unk6) {
    case 0:
        if ((D_8015A6F0->unk82 & 0x100) && (D_8016B8E8->unkEE & 4)) {
            return 0;
        }
        if (D_800A9950 & 0x4000) {
            t = &D_80145564[D_8016B9E0];
        } else {
            t = &D_80145554[D_8016B9E0];
        }
        u = &D_80145210[D_8016B8E8->unk9E];
        n = u->b - t->b;
        n += (u->a - t->a) * 60;
        if (n < -9) {
            return 0;
        }
        if (!func_8012E040(n * 50 + 500)) {
            return 0;
        }
        a = 500;
        if (D_8015A6F0->unk82 & 0x100) {
            a = 1000;
        }
        if (func_8012E040(a)) {
            a = 0x21;
        } else {
            a = 0x22;
        }
        break;
    case 1:
        k = D_8014526C[D_8016B9E0] - 1;
        n = D_8016B594 - k;
        if (n >= 5) {
            return 0;
        }
        if (n <= 0) {
            n = 1;
        }
        if (D_8016B594 < 3) {
            a = 0x22;
            break;
        }
        if (!func_8012E040(1000 / n)) {
            return 0;
        }
        a = 0x22;
        if (!(D_8015967C > D_8014F060)) {
            r = func_8012E040(500);
            a = 0x21;
            if (!r) {
                a = 0x22;
                break;
            }
        }
        func_800FCEB4(a);
        return 1;
    case 2:
        k = D_80145278[D_8016B9E0] - 1;
        n = D_8016B594 - k;
        if (n >= 5) {
            return 0;
        }
        if (n <= 0) {
            n = 1;
        }
        if (D_8016B594 < 3) {
            a = 0x22;
            break;
        }
        if (!func_8012E040(1000 / n)) {
            return 0;
        }
        a = 0x22;
        if (D_8015967C > D_8014F068) {
            break;
        }
        r = func_8012E040(500);
        a = 0x21;
        if (r) {
            break;
        }
        a = 0x22;
        break;
    default:
        return 0;
    }
    func_800FCEB4(a);
    return 1;
}
