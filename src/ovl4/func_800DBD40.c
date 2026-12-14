#include "common.h"

#ifdef TARGET_PC
/* PC: a command is port.h's Gfx, so the two lists of 0x100 commands take twice the N64's bytes.
 * The N64 code names two fields of D_801520B0 as D_801520C0 and D_801520C4. */
void func_800DB6C0(Gfx **);
void func_800DB9D0(Gfx **);
s32 func_80131BA0();
extern s32 D_80045978;
extern u8 D_8014481A;
extern Gfx D_80152190[2][0x100];
extern u16 D_801532B0;

s32 func_800DBD40(void) {
    Gfx *g;
    u8 i;

    if (D_801532B0 == 0) {
        i = D_8014481A;
        g = D_80152190[i];
        func_800DB6C0(&g);
        func_800DB9D0(&g);
        if (g == D_80152190[i]) {
            D_801520B0.work->key |= 0x80;
        } else {
            D_801520B0.work->key &= ~0x80;
        }
        g->w0 = 0xDF000000;
        g->w1 = 0;
        D_801520B0.dl = D_80152190[i];
        D_8014481A = (i + 1) & 1;
    } else if (func_80131BA0() != 0) {
        D_801520B0.work->key |= 0x80;
    }
    D_80045978 = 0;
    return 0;
}
#else
extern s32 func_800DB6C0(u32 **);
extern s32 func_800DB9D0(u32 **);
extern s32 func_80131BA0();
extern s32 D_80045978;
extern u8 D_8014481A;
extern u8 *D_801520C0;
extern u32 *D_801520C4;
extern u8 D_80152190[];
extern u16 D_801532B0;

s32 func_800DBD40(void) {
    u32 *sp10;
    u32 *p;
    u8 i;

    if (D_801532B0 == 0) {
        sp10 = (u32 *)(D_80152190 + (D_8014481A << 11));
        func_800DB6C0(&sp10);
        func_800DB9D0(&sp10);
        if (sp10 == (u32 *)(D_80152190 + (D_8014481A << 11))) {
            *D_801520C4 |= 0x80;
        } else {
            *D_801520C4 &= ~0x80;
        }
        p = sp10;
        i = D_8014481A;
        sp10 = p + 2;
        p[0] = 0xDF000000;
        p[1] = 0;
        D_8014481A = i + 1;
        D_801520C0 = D_80152190 + (i << 11);
        D_8014481A &= 1;
    } else if (func_80131BA0() != 0) {
        *D_801520C4 |= 0x80;
    }
    D_80045978 = 0;
    return 0;
}
#endif
