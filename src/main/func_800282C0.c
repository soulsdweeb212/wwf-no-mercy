#include "common.h"

typedef struct E6 { u16 unk0; u16 unk2; u8 unk4; u8 unk5; } E6;
typedef struct R7 { u8 b0, b1, b2, b3, b4, b5, b6; } R7;
typedef struct S74 { char pad0[0x18]; R7 *unk18; char pad1C[4]; u16 *unk20; } S74;
typedef struct S78 { char pad0[0x14]; u16 *unk14; } S78;
typedef struct S7C { char pad0[0x28]; f32 *unk28; s32 *unk2C; } S7C;
typedef struct Snd {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    s32 unkC;
    char pad10[0x1C];
    f32 unk2C;
    char pad30[0xC];
    s32 unk3C;
    s32 unk40;
    char pad44[8];
    f32 unk4C;
    f32 unk50;
    s32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    s32 unk64;
    char pad68[0xC];
    S74 *unk74;
    S78 *unk78;
    S7C *unk7C;
    char pad80[4];
    E6 *unk84;
    char pad88[0x12];
    u16 unk9A;
    char pad9C[4];
    u16 unkA0;
    char padA2[8];
    u16 unkAA;
    u16 unkAC;
    u16 unkAE;
    char padB0[7];
    u8 unkB7;
    u8 unkB8;
    u8 unkB9;
    u8 unkBA;
    u8 unkBB;
    u8 unkBC;
    u8 unkBD;
    u8 unkBE;
    u8 unkBF;
    u8 unkC0;
    u8 unkC1;
    u8 unkC2;
    u8 unkC3;
    u8 unkC4;
    u8 unkC5;
    u8 unkC6;
    u8 unkC7;
    u8 unkC8;
    u8 unkC9;
    u8 unkCA;
    u8 unkCB;
    u8 unkCC;
    u8 unkCD;
    u8 unkCE;
    u8 unkCF;
    u8 unkD0;
    u8 unkD1;
    u8 unkD2;
    u8 unkD3;
    u8 unkD4;
    u8 unkD5;
    u8 unkD6;
    u8 unkD7;
} Snd;
typedef struct V1C { u8 pad[0x1C]; } V1C;
typedef u8 *(*OpFn)(Snd *, u8 *);
extern OpFn D_80052E74[];
extern const f64 D_80055E78;
extern V1C *D_8008D288;
extern s32 D_8008D298;
void func_8002880C(Snd *, s32);
void func_80028AFC(Snd *);
void func_80028D48(Snd *);
void func_8002DEF0(V1C *, u8);
void func_8002E0B0(V1C *, s32, s32);
void func_8002E1F0(V1C *);

void func_800282C0(Snd *s, s32 ch) {
    u8 *p;
    s32 s2;
    u8 v1;
    u8 a0;
    S7C *s4;
    u16 s1;
    f32 f;

    p = s->unk4;
    /* opcode table read as a byte offset (as in func_80027244): with D_80052E74[a0 & 0x7F]
     * the (plus (mult) sym) address forces the symbol into its own insn and loop.c hoists it */
    while (p != NULL) {
        a0 = *p;
        if (a0 >= 0x80) {
            p = (*(OpFn *)((u8 *)D_80052E74 + ((a0 & 0x7F) << 2)))(s, p + 1);
        } else {
            break;
        }
    }
    s->unk4 = p;
    if (p != NULL) {
        s->unk4C = s->unk50;
        s2 = *s->unk4++;
        if (s->unkD2 != 0) {
            v1 = *s->unk4++;
            if (v1 >= 0x80) {
                v1 &= 0x7F;
                s->unkD2 = 0;
                s->unkD3 = v1;
            }
            if (s2 != 0x60) s->unkBB = v1;
        } else {
            s->unkBB = s->unkD3;
        }
        if (s->unkAC != 0) {
            if (s->unkB7 == 0) {
                s->unk9A = s->unkAC;
            } else {
                s->unkB7 = 0;
                a0 = *s->unk4++;
                if (a0 < 0x80) s->unk9A = a0;
                else s->unk9A = ((a0 & 0x7F) << 8) + *s->unk4++;
            }
        } else {
            a0 = *s->unk4++;
            if (a0 < 0x80) s->unk9A = a0;
            else s->unk9A = ((a0 & 0x7F) << 8) + *s->unk4++;
        }
        s->unk40 = s->unk3C;
        s->unk3C += s->unk9A << 8;
        s->unkAA = 0;
        s->unkD1 = 0;
        s->unkD0 = s->unkCF;
        if (s->unk74 != NULL && s->unk84 == NULL && s->unk74->unk20[s->unkAE] == 0xFFFF) s2 = 0x60;
        if (s2 != 0x60) {
            s4 = s->unk7C;
            if (s->unk84 != NULL) {
                s32 y, d;
                s->unkAE = s->unk84[s2].unk0;
                s->unkBD = s->unk84[s2].unk4 >> 1;
                d = s->unk74->unk18[s->unk84[s2].unk2].b0;
                p = (u8 *)&s->unk74->unk18[s->unk84[s2].unk2];
                if (d == 0) d = 1;
                s->unkBF = d;
                s->unk64 = 0x400 / d;
                s->unkC0 = p[1];
                d = p[2];
                s->unkC6 = d;
                y = p[3];
                s->unk58 = (D_80055E78 / (f32)d) * (f32)(y - s->unkC0);
                s->unkC1 = y;
                d = p[4];
                s->unkC7 = d;
                y = p[5];
                s->unk5C = (D_80055E78 / (f32)d) * (f32)(y - s->unkC1);
                s->unkC2 = y;
                d = p[6];
                s->unkC8 = d;
                s->unk60 = D_80055E78 / (f32)d;
                s2 = s->unk84[s2].unk5;
            }
            if (s->unkD6 == 0) func_80028AFC(s);
            if (s->unkD4 != 0) func_80028D48(s);
            s1 = s->unkAE;
            if (s->unk74 != NULL) s1 = s->unk74->unk20[s1];
            else s1 = s->unk78->unk14[s1];
            if (s->unkD7 == 0) {
                s->unk8 = s4->unk2C[s1];
                if (s->unkC9 != 0 && s->unkA0 != 0) {
                    s->unkA0 = 0;
                    func_8002E0B0(&D_8008D288[ch], 0, D_8008D298);
                } else {
                    func_8002880C(s, ch);
                }
            }
            f = (f32)s2 + s4->unk28[s1];
            s->unk2C = f;
            a0 = s->unkB9 * (1 - s->unkBA);
            if (a0 & 0x80) s->unk2C = f + (f32)(a0 - 0x100);
            else s->unk2C = f + (f32)a0;
            if (s->unkCA != s->unkCC) {
                s->unkCC = s->unkCA;
                func_8002DEF0(&D_8008D288[ch], s->unkCB + (((0x80 - s->unkCB) * s->unkCC) >> 7));
            }
        } else {
            if (s->unkC3 < 4) {
                s->unkC3 = 4;
                s->unkC5 = 1;
                s->unk54 = s->unkC;
                s->unkCD = s->unkC4;
            }
        }
    } else {
        if (s->unkC9 != 0) {
            s->unkC9 = 0;
            func_8002E0B0(&D_8008D288[ch], 0, D_8008D298);
            func_8002E1F0(&D_8008D288[ch]);
        }
    }
}
