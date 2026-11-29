#include "common.h"

extern u32 D_80045728[], D_80045730[], D_80045744[], D_80045750[], D_80045760[], D_80045778[], D_80045788[], D_80045790[], D_80045798[];
extern u8 D_80045758[], D_8004575C[];
void func_80005F50(u8 *, s64, s32, s32);
typedef struct L {
    u8 b18,b19,b1A,b1B,b1C,b1D,b1E,b1F,b20,b21,b22,b23,b24,b25,b26,b27,b28,b29,b2A,b2B,b2C,b2D,b2E,b2F,b30,b31,b32,pad33;
    s16 h34; u8 b36,b37; s16 h38; u8 b3A,b3B,b3C,b3D,b3E,b3F;
    s16 h40,h42,h44,h46; u8 b48,b49,b4A,b4B; u32 f4C,f50; u16 h54; u8 b56,pad57;
} L;
#define B(n) l.n = *p; break
void func_80006B40(u16 *p, u8 *out) {
    L l;
    u8 *q;
    s16 i;
    for (i = 0; i < 0x20; i++) out[i] = 0;
    q = (u8 *)&l;
    for (i = 0; (u16)i < 0x40; i++) *q++ = 0;
    for (i = 0; i < 0x37; i++) {
        switch (i) {
        case 0: l.f4C |= D_80045728[(s16)*p]; break;
        case 1: l.f4C |= D_80045730[(s16)*p]; break;
        case 2: l.f4C |= D_80045744[(s16)*p]; break;
        case 3: l.b18 = (u8)*p + 1; break;
        case 4: B(b19);
        case 5: l.f4C |= D_80045750[(s16)*p]; break;
        case 6: l.f4C |= (s16)*p; break;
        case 7: B(b2E);
        case 8: l.f4C |= D_80045760[(s16)*p]; break;
        case 9: l.f4C |= D_80045778[(s16)*p]; break;
        case 10: B(b2F);
        case 11: l.b1B = D_80045758[(s16)*p]; break;
        case 12: l.b1A = D_8004575C[(s16)*p]; break;
        case 13: B(b1D);
        case 14: l.b1F = (u8)*p + 1; break;
        case 15: l.f4C |= D_80045788[(s16)*p]; break;
        case 16: l.f4C |= D_80045790[(s16)*p]; break;
        case 17: B(b2C);
        case 18: B(b1E);
        case 20: B(b20);
        case 19: B(b21);
        case 21: B(b22);
        case 22: B(b23);
        case 23: B(b24);
        case 24: B(b25);
        case 25: B(b26);
        case 26: B(b27);
        case 27: B(b28);
        case 28: B(b29);
        case 29: B(b2A);
        case 30: B(b2B);
        case 31: B(h40);
        case 32: B(h42);
        case 33: B(h44);
        case 34: B(h46);
        case 35: B(b48);
        case 36: B(b49);
        case 37: B(b4A);
        case 38: B(b4B);
        case 39: l.f4C |= D_80045798[(s16)*p]; break;
        case 40: B(b2D);
        case 41: B(b56);
        case 42: B(b30);
        case 43: B(b31);
        case 44: B(b32);
        case 45: B(h34);
        case 46: B(b36);
        case 47: B(b37);
        case 48: B(h38);
        case 49: B(b3A);
        case 50: B(b3B);
        case 51: B(b3C);
        case 52: B(b3D);
        case 53: B(b3E);
        case 54: B(b3F);
        }
        p++;
    }
    l.b1C = (s8)l.b1B / 2;
    if (l.h46) l.f4C |= 0x10000000;
    func_80005F50(0, 0, 0, 0);
#define S(n, bits) func_80005F50(out, (s8)l.n, bits, 1)
#define H(n, bits) func_80005F50(out, (s16)l.n, bits, 1)
#define U(n, bits) func_80005F50(out, l.n, bits, 1)
    S(b18,3); S(b19,4); S(b1A,3); S(b1B,4); S(b1C,4); S(b1D,3); S(b1E,3); S(b1F,3);
    S(b20,5); S(b21,6); S(b22,4); S(b23,4); S(b24,4); S(b25,4); S(b26,4); S(b27,4);
    S(b28,4); S(b29,4); S(b2A,4); S(b2B,4); S(b2C,3); S(b2D,5); S(b2E,3); S(b2F,3);
    S(b30,4); S(b31,3); S(b32,3); H(h34,9); S(b36,4); S(b37,4); H(h38,9);
    S(b3A,4); S(b3B,3); S(b3C,3); S(b3D,4); S(b3E,4); S(b3F,3);
    H(h40,12); H(h42,12); H(h44,12); H(h46,12);
    U(b48,3); U(b49,3); U(b4A,3); U(b4B,3);
    func_80005F50(out, l.f4C, 0x20, 1);
    func_80005F50(out, l.f50, 1, 1);
    U(h54,1);
    U(b56,4);
}
