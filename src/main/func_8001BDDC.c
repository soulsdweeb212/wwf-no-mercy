#include "common.h"

typedef struct Ent { s32 unk0; char pad4[0x1C]; f32 unk20; f32 unk24; } Ent;
typedef struct R1 { Ent *p; char pad[0xD8]; } R1;
typedef struct R2 { u8 b; char pad[0xDB]; } R2;
typedef struct Q { f32 f; char pad[0xB20]; } Q;
#ifdef TARGET_PC
/* PC: the size of the variable (asm/data/57270.bss.s: 4 bytes) and the type other files give it. The N64 code reads
 * D_8007D780[1], which is the address of D_8007D784, a variable of its own; the PC names it so (below). */
extern f32 D_8007D780;
#else
extern f32 D_8007D780[2];
#endif
extern f32 D_8007D784, D_8007D788;
extern s16 D_8007D794, D_8007D798;
extern s32 D_8007D79C, D_8007D7A0;
extern f64 D_80055D30, D_80055D38, D_80055D40, D_80055D50;
extern const f64 D_80055D48;
extern R1 D_800785C4[];
extern R2 D_800785C8[];
extern u8 D_800785CC[], D_8007885C, D_8007A2A8[], D_8007A3B0[], D_8007AB28[], D_8007AB40[], D_8007AC08[];
extern u8 D_8005089C;
extern s8 D_8005089D;
extern s32 D_8007AC04, D_80097EC0;
extern u8 D_80097FD8;
extern u16 D_8009FDE0;
extern Q D_800A1204[];
extern s16 D_800A9352;
extern u8 D_8007A290[];
f32 func_8000567C(f32);
#ifdef TARGET_PC
/* PC: func_80010FC4 (src/main/func_80010FC4.c) takes three s32 and stores them unchanged. The N64 declaration below
 * gives it f32 parameters; because the first parameter is a pointer, the N64 passes the floats in a1 to a3, where the
 * function reads them as integers, so it stores each float's bits. On the PC the floats would travel in xmm
 * registers, which the function does not read, so the PC calls it with the definition's types and passes each float's
 * bits (f32_bits). */
void func_80010FC4(void *, s32, s32, s32);
static inline s32 f32_bits(f32 f) {
    s32 bits;
    __builtin_memcpy(&bits, &f, sizeof(bits));
    return bits;
}
#else
void func_80010FC4(void *, f32, f32, f32);
#endif
void func_80002268(void *);
void func_8000E670(f32 *, f32 *, f32 *);
f32 sqrtf(f32);
s32 func_800EE69C(void);
#ifdef TARGET_PC
/* PC: the type of the definition (src/ovl4/func_800EE640.c), which takes no parameter. The PC program links overlay 4
 * in, so the call reaches it by name. */
u16 func_800EE640(void);
#else
u16 func_800EE640(void *);
#endif
void func_8001AF80(void *, s32, s32);
void func_8001D21C(void);
void func_8001DA04(void);
void func_8001DF38(void);
void func_8001ED20(void);

void func_8001BDDC(void) {
    f32 sp10, sp14, sp18;
    f64 lim, ref;
    s32 s4, a1, a3, v1, idx;
    u16 i;
    s32 gm;
    s8 s3;
    f32 t;
    f32 z;
    u8 *p1;
    u8 *p0;

    lim = D_80055D30;
    s4 = 0xFF;
#ifdef TARGET_PC
    /* PC: D_8007D780[0] is D_8007D780 and D_8007D780[1] is D_8007D784 (see the declaration). */
    if (lim < (f64)func_8000567C(D_8007D780 - D_8007D784)) {
        D_8007D784 = D_8007D784 + D_8007D788;
    } else {
        D_8007D780 = -((f64)D_8007D780 * D_80055D38);
        if ((f64)func_8000567C(D_8007D780) < lim) {
            D_8007D780 = 0;
            D_8007D784 = 0;
            D_8007D788 = 0;
        } else {
            D_8007D788 = (f64)(D_8007D780 - D_8007D784) * D_80055D40;
        }
    }
#else
    if (lim < (f64)func_8000567C(D_8007D780[0] - D_8007D780[1])) {
        D_8007D780[1] = D_8007D780[1] + D_8007D788;
    } else {
        D_8007D780[0] = -((f64)D_8007D780[0] * D_80055D38);
        if ((f64)func_8000567C(D_8007D780[0]) < lim) {
            D_8007D780[0] = 0;
            D_8007D780[1] = 0;
            D_8007D788 = 0;
        } else {
            D_8007D788 = (f64)(D_8007D780[0] - D_8007D780[1]) * D_80055D40;
        }
    }
#endif
    if (D_8007D798 != 0x1E) {
        if (!(D_8007885C & 0x80)) {
            for (i = 0; i < 10; i++) {
                ref = (f64)D_800785C4[0].p->unk20 - D_80055D48;
                idx = i + 3;
                if ((f64)D_800785C4[idx].p->unk20 < ref) {
                    D_800785C8[idx].b = 5;
                    D_800785C4[idx].p->unk24 = 500.0f;
                    D_800785C4[idx].p->unk0 = 0;
                } else {
                    D_800785C8[idx].b = 0;
                    D_800785C4[idx].p->unk24 = 25000.0f;
                    D_800785C4[idx].p->unk0 = 1;
                }
            }
            if ((D_80097EC0 & 0x100000) && D_80097FD8 == 3) {
                D_8007A2A8[0] |= 0x80;
            }
        }
    }
    z = 0.0f;
#ifdef TARGET_PC
    /* PC: the N64 passes 0.0f's bits in a1 and a3 and the word of D_8007D784 in a2 (asm: mfc1 from fs0, lw). */
    func_80010FC4(D_800785CC, f32_bits(z), f32_bits(D_8007D784), f32_bits(z));
#else
    func_80010FC4(D_800785CC, z, D_8007D784, z);
#endif
    func_80002268(D_800785CC - 0x1C);
    if (D_8007AC04 != 0) {
        func_8000E670(&sp10, &sp14, &sp18);
        t = sqrtf(sp10 * sp10 + sp18 * sp18);
        gm = D_80097FD8;
        sp14 = t;
        if (gm == 1) {
            v1 = func_800EE69C();
            if (v1 == 2) D_8007D79C = gm;
            if ((D_8007D79C != 0) | (v1 != 0)) {
                sp10 = z;
                for (i = 0; i < 4; i++) {
                    sp18 = D_800A1204[i].f;
                    if (sp10 < sp18) sp10 = sp18;
                }
                sp10 = sp10 - 100.0f;
                sp14 = sp10 * 0.0033333334f;
                if ((f64)sp14 < 0.0) sp14 = 0.0f;
                else if (D_80055D50 < (f64)sp14) sp14 = 1.0f;
                if (D_8007D79C == 0) {
                    a1 = (u32)(sp14 * 255.0f);
                    s4 = a1;
                }
            } else {
                sp14 = z;
            }
        } else if (t < 600.0f) {
            sp14 = z;
        }
        s3 = 0;
        D_800A9352 = 0;
        if (D_8007D794 != 0) {
            s32 k;
            s3 = (D_8007D794 & 2) * 2 - 2;
            p1 = D_8007A3B0;
            do {
                i = 0;
            } while (0);
            z = 0.0f;
            k = s3;
            p0 = p1 + 0x1C;
            for (; i < 7; ) {
#ifdef TARGET_PC
                /* PC: the N64 passes 0.0f's bits in a1 and a3 and the bits of k converted to a float in a2 (asm:
                 * cvt.s.w, then mfc1). */
                func_80010FC4(p0, f32_bits(z), f32_bits((f32)k), f32_bits(z));
#else
                func_80010FC4(p0, z, (f32)k, z);
#endif
                i++;
                p1 += 0xDC;
                p0 = p1 + 0x1C;
            }
            D_8007D794 = D_8007D794 - 1;
#ifdef TARGET_PC
            /* PC: func_800EE640 takes no parameter; the N64 call's argument has no effect. */
            D_8009FDE0 = func_800EE640();
#else
            D_8009FDE0 = func_800EE640(p0);
#endif
            if ((D_8009FDE0 & 1)) D_8009FDE0 = 1;
            else if (D_8009FDE0 & 2) D_8009FDE0 = 2;
            if (D_8009FDE0 != 0) D_800A9352 = s3;
        }
        if (sp14 == 0.0f) {
            D_8005089C = 0;
            D_8007AB40[0] |= 0x80;
        } else {
            a3 = D_8005089C;
            a1 = a3 & 0xFF;
            if ((s4 & 0xFF) != a1 || s3 != D_8005089D) {
                D_8007AB40[0] &= 0x7F;
                if (D_80097FD8 != 3 && a1 + 8 < (s4 & 0xFF)) s4 = a3 + 8;
                func_8001AF80(D_8007AC08, s4 & 0xFF, D_8005089D);
                D_8005089C = s4;
                D_8005089D = s3;
            }
        }
    }
    if (D_8007D798 != 0x1E) {
        if (D_80097EC0 & 0x10000) {
            func_80002268(D_8007A3B0);
            func_80002268(D_8007AB28);
        }
        if (D_80097EC0 & 0x100000) func_80002268(D_8007A290);
        func_8001D21C();
        func_8001DA04();
        func_8001DF38();
        if (D_80097FD8 != 3) func_8001ED20();
    }
    D_8007D7A0++;
}
