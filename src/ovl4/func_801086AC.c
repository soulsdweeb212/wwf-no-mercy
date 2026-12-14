#include "common.h"

typedef struct C {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0x12];
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[4];
    s16 unk50;
    char pad52[0x4A];
    s32 unk9C;
} C;
typedef struct D {
    char pad0[0xA2];
    s16 unkA2;
} D;
typedef struct Info {
    s32 unk0;
    s32 unk4;
} Info;
extern u16 D_8014D218[];
extern f64 D_801504B8;
extern D *D_80159618;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#else
extern f32 D_80159674;
extern f32 D_8015967C;
#endif
extern C *D_8015A6F0;
#ifdef TARGET_PC
/* PC: D_8016B9C8 is inside the object at D_8016B9C0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_8016B9C0[3];
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_8016B9C0;
extern f32 D_8016B9C8;
#endif
s8 func_800F8594(Info *);
void func_800FCEB4(s32);
f32 func_8012E0F0(f32);

void func_801086AC(void) {
    Info info;
    C *s;
    s32 t;
    f32 d;

    switch (D_8015A6F0->unk4) {
        case 0:
            if (!func_800F8594(&info)) {
                func_800FCEB4(0);
                return;
            }
            s = D_8015A6F0;
            s->unk10 = D_8014D218[info.unk0];
            t = info.unk4;
            s->unk9C = t;
            switch (s->unk48) {
                case 0x13:
                    if (t < D_80159618->unkA2) {
                        s->unk4 = 1;
                        break;
                    }
                    s->unk4 = 2;
                    break;
                case 0x10:
                    if (t >= s->unk50) {
                        func_800FCEB4(0);
                        return;
                    }
                    s->unk4 = 2;
                    break;
                default:
                    func_800FCEB4(0);
                    return;
            }
            break;
        case 1:
            switch (D_8015A6F0->unk48) {
                case 0x13:
                    switch (D_8015A6F0->unk10) {
                        case 0x400:
                        case 0x800:
                            d = func_8012E0F0(D_80159674 - D_8016B9C0);
                            break;
                        case 0x100:
                        case 0x200:
                        default:
                            d = func_8012E0F0(D_8015967C - D_8016B9C8);
                            break;
                    }
                    if (d > D_801504B8) {
                        func_800FCEB4(0);
                        return;
                    }
                    if (D_8015A6F0->unk9C >= D_80159618->unkA2) {
                        D_8015A6F0->unk4++;
                    }
                    break;
                case 0x10:
                    D_8015A6F0->unk4 = 2;
                    break;
                default:
                    func_800FCEB4(0);
                    return;
            }
            break;
        case 2:
            switch (D_8015A6F0->unk48) {
                case 0x10:
                case 0x13:
                    D_8015A6F0->unkC = D_8015A6F0->unk10 | 4;
                    D_8015A6F0->unk4++;
                    break;
                default:
                    func_800FCEB4(0);
                    return;
            }
            break;
        case 3:
            switch (D_8015A6F0->unk24) {
                case 2:
                    D_8015A6F0->unkE = 0x8000;
                    break;
                case 4:
                    func_800FCEB4(0x77);
                    break;
                case 0x1A:
                    break;
                default:
                    func_800FCEB4(0);
                    return;
            }
            break;
    }
}
