#include "common.h"

#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle, and the type it stands for needs a name */
typedef struct { char pad[0x18]; f32 a; char pad1C[4]; f32 b; } Pl8C;
#endif
typedef struct {
    s32 unk0;
    s32 state;
    char pad8[4];
    u16 unkC;
    char padE[2];
    u16 unk10;
    char pad12[0xE];
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    char pad64[4];
    f32 unk68;
    char pad6C[0x20];
#ifdef TARGET_PC
    u32 unk8C;
#else
    struct { char pad[0x18]; f32 a; char pad1C[4]; f32 b; } *unk8C;
#endif
    char pad90[0x10];
    f32 unkA0;
} Pl;
typedef struct { char pad[0x18]; s32 unk18; } En;
typedef struct { char pad[0x80]; u16 unk80; } En2;
extern s32 D_8014D238[];
extern u16 D_8014D258[];
extern f64 D_8014FD00, D_8014FD08, D_8014FD10, D_8014FD18;
extern En2 *D_80159618;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#else
extern f32 D_80159674, D_8015967C;
#endif
extern Pl *D_8015A6F0;
extern En *D_8016B8E8;
extern char D_8016B9C0[];
void func_800FCEB4(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
s32 func_8012E1CC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(void *, f32 *);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C and func_8012ED34 */
f32 func_8012ED0C(f32, f32);
s32 func_8012ED34(f32, f32);
#endif

void func_800FF288(void) {
    f32 *t;
    s32 d;
    s32 v;
    s32 w;

    switch (D_8015A6F0->state) {
    case 0:
        t = &D_80159674;
        d = func_8012E1E4(D_8016B9C0, t);
        if (func_8012ED0C(*t, D_8015967C) > D_8014FD00) {
            if (func_8012E0DC(func_8012E294(D_8014D238[func_8012E1CC(func_8012ED34(*t, D_8015967C))], D_8014D238[d])) < 0x300) {
                w = func_8012E040(500) ? 2 : -2;
                d = (d + w) & 7;
            }
        }
        D_8015A6F0->unkA0 = 0.0f;
        D_8015A6F0->unk10 = D_8014D258[d];
        D_8015A6F0->state++;
        break;
    case 1:
        if (D_8015A6F0->unk24 != 1) {
            func_800FCEB4(0);
            break;
        }
        if (D_8015A6F0->unk68 < D_8014FD08) {
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            break;
        }
        if (D_8015A6F0->unk0 == 0xB) {
            D_8015A6F0->unkA0 = SLOT_PTR(Pl8C, D_8015A6F0->unk8C)->a;
            D_8015A6F0->unk10 = 0x4000;
        } else {
            D_8015A6F0->unkA0 = SLOT_PTR(Pl8C, D_8015A6F0->unk8C)->b;
            D_8015A6F0->unk10 = 0xC000;
        }
        D_8015A6F0->unkC = 4;
        D_8015A6F0->state++;
        break;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 2:
            if (D_8016B8E8->unk18 != 2) {
                break;
            }
            if (D_8015A6F0->unk60 < D_8014FD10 && func_8012E040(D_8015A6F0->unk20)) {
                switch (D_8015A6F0->unk48) {
                case 8:
                case 0xB:
                    D_8015A6F0->unkC = 0x20;
                    return;
                }
            }
            if (D_8015A6F0->unk68 < D_8015A6F0->unkA0 + D_8014FD18) {
                if (D_80159618->unk80 & 5) {
                    if (func_8012E040(D_8015A6F0->unk20)) {
                        v = func_8012DFF4();
                        if (v < 0xC8) {
                            D_8015A6F0->unkC = 0x10;
                        } else if (v < 0x258) {
                            D_8015A6F0->unkC = 0x20;
                        } else {
                            func_800FCEB4(0x77);
                        }
                    } else {
                        func_800FCEB4(0x77);
                    }
                } else {
                    D_8015A6F0->unkC = D_8015A6F0->unk10;
                }
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 5:
        case 8:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
