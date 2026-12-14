#include "common.h"

typedef struct {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x82];
    s16 unk9E;
    char padA0[0x43];
    u8 unkE3;
    char padE4[5];
    u8 unkE9;
    char padEA[5];
    u8 unkEF;
} P;
typedef struct {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(P) unk2C;
    SLOT_OF(P) unk30;
} A;
typedef struct {
    s32 unk0;
    char pad4[4];
    s32 unk8;
    char padC[8];
    s32 unk14;
    char pad18[0x68];
    u16 unk80;
    char pad82[2];
    u16 unk84;
    char pad86[0x16];
    u16 unk9C;
    char pad9E[0x58];
    u8 unkF6;
    char padF7[0x261];
} E358;
extern E358 D_80159990[];
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
void func_800EC880(P *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698, func_8012F848, func_80130878 and func_80142E24 */
s32 func_80142E24(P *);
void func_800EC698(P *, s32, s32);
s32 func_80130878(P *, s32);
void func_8012F848(P *, s32, s32);
#endif
s32 func_8012069C(P *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(P *, P *, s32);
#endif
void func_80122B18(P *);
void func_8012F660(A *, s32);

void func_801241E0(A *a) {
    P *p = SLOT_PTR(P, a->unk2C);
    s32 i;

    switch (p->unk18) {
    case 0:
        if (p->unkEF & 1) {
            func_800EC880(p, 0x68);
            func_8012F848(SLOT_PTR(void, a->unk2C), func_80142E24(SLOT_PTR(void, a->unk2C)) * 5 + 0x30CE, 3);
        } else {
            func_800EC698(p, a->unk0, (p->unk14 == 0x2A) ? 0xDF : 0xDE);
            func_8012F848(SLOT_PTR(void, a->unk2C), func_80130878(SLOT_PTR(void, a->unk2C), 0), 3);
        }
        SLOT_PTR(P, a->unk2C)->unk18++;
        break;
    case 1:
        D_80162A7C &= ~D_8014DB60[a->unk0];
        if (SLOT_PTR(P, a->unk30)->unkE9 & 4) {
            i = func_8012069C(SLOT_PTR(P, a->unk2C), 0, 0x17);
            if (i != -1) {
                if (D_80159990[i].unkF6 & 5) {
                    func_800EC990(SLOT_PTR(void, a->unk2C), SLOT_PTR(void, a->unk30), 0);
                    D_80159990[i].unk84 |= 4;
                }
                SLOT_PTR(P, a->unk2C)->unkE3 = 0;
                SLOT_PTR(P, a->unk2C)->unk18++;
            }
        } else {
            i = func_8012069C(SLOT_PTR(P, a->unk2C), 0, 0x14);
            if (i != -1) {
                func_800EC990(SLOT_PTR(void, a->unk2C), SLOT_PTR(void, a->unk30), 0);
                if (D_80159990[i].unk80 & 0x40) {
                    if (D_80159990[i].unk14 == 0x81) {
                        D_80159990[i].unk9C |= 4;
                        D_80159990[i].unk0 = SLOT_PTR(P, a->unk2C)->unk9E;
                    } else {
                        D_80159990[i].unk9C |= 0x10;
                    }
                } else {
                    D_80159990[D_80159990[i].unk8].unk9C |= 0x10;
                }
                SLOT_PTR(P, a->unk2C)->unkE3 = 0;
                SLOT_PTR(P, a->unk2C)->unk18++;
            }
        }
    case 2:
        func_80122B18(SLOT_PTR(P, a->unk2C));
        func_8012F660(a, 0);
        break;
    }
}
