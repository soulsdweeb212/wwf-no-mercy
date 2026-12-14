#include "common.h"

typedef struct {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0xA];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    char pad28[0x14];
    s16 unk3C;
    s16 unk3E;
    char pad40[2];
    s16 unk42;
    char pad44[8];
    s16 unk4C;
} StateA6F0;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x6A];
    u16 unk82;
    char pad84[0x14];
    u16 unk98;
    char pad9A[0x4F];
    u8 unkE9;
} S9618;
typedef struct {
    char pad0[0x14];
    s32 unk14;
} SB8E8;
extern StateA6F0 *D_8015A6F0;
extern S9618 *D_80159618;
extern SB8E8 *D_8016B8E8;
#ifdef TARGET_PC
/* PC: these names are inside the objects at D_80159674 and D_8016B9C0. Variables of their own would be other
 * memory, and the compiler takes two names for two objects, so the PC goes through those objects. */
extern f32 D_80159674[3];
extern f32 D_8016B9C0[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_80159674;
extern f32 D_8015967C;
extern f32 D_8016B9C0;
extern f32 D_8016B9C8;
#endif
extern u16 D_8014D218[];
f32 func_80107584(StateA6F0 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
s32 func_8012E040();
#endif
void func_800FCEB4(s32);

void func_80102660(void) {
    s32 n;
    StateA6F0 *p;
    StateA6F0 *q;
    f32 f;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8016B8E8->unk14 == 0x49) {
            switch (D_8015A6F0->unk42) {
            case 0:
            case 2:
                if (D_80159674 > D_8016B9C0) {
                    D_8015A6F0->unk10 = 0x100;
                } else {
                    D_8015A6F0->unk10 = 0x200;
                }
                break;
            case 1:
            case 3:
                if (D_8015967C > D_8016B9C8) {
                    D_8015A6F0->unk10 = 0x800;
                } else {
                    D_8015A6F0->unk10 = 0x400;
                }
                break;
            }
        }
        D_8015A6F0->unk4++;
        break;
    case 1:
        switch (D_8015A6F0->unk24) {
        case 61:
            if (!(D_80159618->unk82 & 0x400)) {
                func_800FCEB4(0);
                break;
            }
            switch (D_80159618->unk14) {
            case 0xC6:
                if (D_8015A6F0->unk3E >= 0x33) {
                    func_800FCEB4(0);
                    return;
                }
                break;
            case 0xC7:
                func_800FCEB4(0);
                return;
            }
        case 7: case 15: case 20: case 38: case 40: case 59: case 60:
            if (D_8016B8E8->unk14 == 0x49) {
                u16 m;
                p = D_8015A6F0;
                m = D_80159618->unk98;
                if (!(m & D_8014D218[p->unk42])) {
                    f = func_80107584(p);
                    q = D_8015A6F0;
                    n = q->unk20 * f;
                    if (q->unk1C < 7) {
                        if (q->unk1C >= 5 && (D_80159618->unkE9 & 8) && q->unk4C - q->unk3C >= 0x29) {
                            n = 0x3E8;
                        }
                    }
                    if (func_8012E040(n) != 0) {
                        D_8015A6F0->unkE = 0xC030;
                    }
                    break;
                }
                p->unkC = p->unk10;
            }
            p = D_8015A6F0;
            f = func_80107584(p);
            q = D_8015A6F0;
            n = q->unk20 * f;
            if (q->unk1C < 7) {
                if (q->unk1C >= 5 && (D_80159618->unkE9 & 8) && q->unk4C - q->unk3C >= 0x29) {
                    n = 0x3E8;
                }
            }
            if (func_8012E040(n) != 0) {
                D_8015A6F0->unkE = 0xC030;
            }
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
