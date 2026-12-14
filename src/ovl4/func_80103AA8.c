#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Box { s16 x0; s16 pad2; s16 z0; s16 x1; s16 pad8; s16 z1; char padC[0x18]; u16 unk24; } Box;
typedef struct Ctl {
    s32 unk0;
    s32 state;
    s32 unk8;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[6];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x1A];
    s16 unk42;
    char pad44[0x10];
    s16 unk54;
    s16 unk56;
    char pad58[8];
    f32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[0x18];
    s32 unk9C;
} Ctl;
typedef struct Wr {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x6A];
    u16 unk82;
    char pad84[0x14];
    u16 unk98;
    char pad9A[0x62];
    f32 unkFC;
    f32 unk100;
    f32 unk104;
    char pad108[0x240];
    SLOT_OF(Box) unk348;
} Wr;
extern Ctl *D_8015A6F0;
extern Wr *D_80159618;
extern Wr *D_8016B8E8;
extern s32 D_800A9950;
extern s32 D_80159628;
extern u16 D_8014D218[];
extern u16 D_8014D258[];
extern const f64 D_801500E0;
void func_800FCEB4(s32);
u16 func_800FD934(void);
#ifdef TARGET_PC
s32 func_8012D82C(void *, void *, f32 *, void **);
#else
s32 func_8012D82C(Wr *, Vec3 *, f32 *, f32 *);
#endif
s32 func_8012DFF4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(Vec3 *, Vec3 *);
#endif

void func_80103AA8(void) {
    Vec3 a;
    f32 b[3];
#ifdef TARGET_PC
    void *hit; /* PC: func_8012D82C stores an address there, 8 bytes; the N64 puts it into b[1], which nothing reads */
#endif
    Vec3 c;
    Vec3 d;
    Box *bx;
    u32 t;
    Ctl *p = D_8015A6F0;

    switch (p->state) {
    case 0:
        if (p->unk24 != 1) break;
        p->unkC = 0;
        a.x = D_80159618->unkFC - D_8016B8E8->unkFC;
        a.z = D_80159618->unk104 - D_8016B8E8->unk104;
        a.y = 0.0f;
#ifdef TARGET_PC
        if (func_8012D82C(D_8016B8E8, &a, &b[0], &hit)) {
#else
        if (func_8012D82C(D_8016B8E8, &a, &b[0], &b[1])) {
#endif
            D_8015A6F0->unk10 = 0;
            a.z = 0.0f;
            if (D_8016B8E8->unkFC < a.z) {
                a.x = 300.0f;
                D_8015A6F0->unk10 = 0x100;
            } else {
                a.x = -300.0f;
                D_8015A6F0->unk10 = 0x200;
            }
#ifdef TARGET_PC
            if (!func_8012D82C(D_8016B8E8, &a, &b[0], &hit)) b[0] = 300.0f;
#else
            if (!func_8012D82C(D_8016B8E8, &a, &b[0], &b[1])) b[0] = 300.0f;
#endif
            a.x = 0.0f;
            if (D_8016B8E8->unk104 < a.x) {
                a.z = 300.0f;
                D_8015A6F0->unk10 |= 0x800;
            } else {
                a.z = -300.0f;
                D_8015A6F0->unk10 |= 0x400;
            }
#ifdef TARGET_PC
            if (!func_8012D82C(D_8016B8E8, &a, &b[2], &hit)) b[2] = 300.0f;
#else
            if (!func_8012D82C(D_8016B8E8, &a, &b[2], &b[1])) b[2] = 300.0f;
#endif
            if (b[0] > b[2]) {
                D_8015A6F0->unk10 &= 0x300;
            } else {
                D_8015A6F0->unk10 &= 0xC00;
            }
            D_8015A6F0->unk18 = func_8012DFF4() & 0x1D;
            D_8015A6F0->unk9C = 1;
        } else {
            D_8015A6F0->unk10 = func_800FD934();
            D_8015A6F0->unk18 = func_8012DFF4() & 0x16;
            D_8015A6F0->unk9C = 0;
        }
        D_8015A6F0->state++;
        return;
    case 1:
        if (p->unk24 != 1) break;
        if (--p->unk18 <= 0) break;
        if (p->unk60 < D_801500E0 && p->unk9C == 0) func_800FCEB4(0);
        if (D_8015A6F0->unk56 != D_80159618->unk14) func_800FCEB4(0);
        if ((D_8016B8E8->unk82 & 4) && D_8015A6F0->unk9C == 0 && D_8016B8E8->unk98 != 0) break;
        if (!(D_800A9950 & 0x2000) && (bx = SLOT_PTR(Box, D_8016B8E8->unk348)) != NULL) {
            t = bx->unk24;
            if (t - 0x2E < 3 || t - 0x33 < 3 || t - 0xBC < 8) {
                c.x = D_8016B8E8->unkFC;
                c.z = D_8016B8E8->unk104;
                c.y = 0.0f;
                d.x = (f32)(SLOT_PTR(Box, D_8016B8E8->unk348)->x0 + SLOT_PTR(Box, D_8016B8E8->unk348)->x1) * 0.5f;
                d.z = (f32)(SLOT_PTR(Box, D_8016B8E8->unk348)->z0 + SLOT_PTR(Box, D_8016B8E8->unk348)->z1) * 0.5f;
                d.y = 0.0f;
                D_8015A6F0->unk10 = D_8014D258[func_8012E1E4(&c, &d)];
                D_8015A6F0->unkE |= 2;
            }
        }
        D_8015A6F0->unkC = D_8015A6F0->unk10;
        if ((D_8015A6F0->unk82 & 0x100) && D_8015A6F0->unk9C == 0) {
            if (D_8015A6F0->unk42 != D_8015A6F0->unk54) {
                D_8015A6F0->unkC = D_8014D218[D_8015A6F0->unk54];
            }
        }
        if (D_8015A6F0->unk9C != 0) {
            if (D_80159628 >= 0xA || (D_8016B8E8->unk82 & 0x40)) {
                D_8015A6F0->unkE |= 8;
            }
        }
        return;
    default:
        return;
    }
    func_800FCEB4(0);
}
