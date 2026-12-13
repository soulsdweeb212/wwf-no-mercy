#include "common.h"

typedef struct E {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char pad10[4];
    s32 unk14;
    char pad18[0x58];
    s32 unk70;
    s32 unk74;
    char pad78[8];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[4];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    s16 unk9E;
    char padA0[0x43];
    s8 unkE3;
    char padE4[6];
    u8 unkEA;
    char padEB;
    u8 unkEC;
    char padED[0x239];
    s8 unk326;
    char pad327[0x31];
} E;
extern E D_80159990[];
extern f64 D_80151A68;
void func_80141880(E *, s32);
void func_800EC8EC(E *, E *);
void func_800EB730(E *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(E *, s32);
#endif
void func_8012265C(E *, E *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(E *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801227A4 */
s32 func_801227A4(E *, E *, E *, s32);
#endif

void func_8013A2F0(E *a, E *b) {
    s32 i;

    a->unkE3 = 0;
    switch (b->unk14) {
    case 68: case 72: case 74:
        b->unk9C |= 0x10;
        return;
    case 69: case 73: case 75:
        D_80159990[b->unk8].unk9C |= 0x10;
        return;
    }
    b->unk0 = a->unk9E;
    if (a->unkC != b->unk9E) {
        b->unk8 = a->unk9E;
    }
    func_80141880(b, 0);
    func_800EC8EC(a, b);
    if (a->unkEA & 0x80) {
        b->unk326 = b->unk326 * D_80151A68;
    }
    if (b->unk82 & 8) {
        func_800EB730(b, 0xB2);
        b->unk84 |= 3;
        return;
    }
    if (b->unk80 & 8) {
        func_800EB6D4(b, 0x63);
        return;
    }
    b->unk70 = 0x800;
    b->unk74 = 0;
    func_8012265C(a, b, 0);
    if (b->unk8A & 2) {
        b->unk74 |= 0x2000000;
    }
    if (b->unk14 == 0x1B) {
        func_8011D05C(b, -10);
    }
    if (b->unk82 & 2) {
        func_800EB730(b, 0x70);
        return;
    }
    if (b->unk14 == 0x81) {
        b->unk9C |= 4;
        return;
    }
    if (b->unk14 == 0x82) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unk14 == 0x81) {
                if (b->unk8A & 2) {
                    D_80159990[i].unk8A |= 2;
                } else {
                    D_80159990[i].unk8A &= 0xFFFD;
                }
                D_80159990[i].unk9C |= 0x10;
                b->unk8 = i;
                b->unk4 = a->unk9E;
                return;
            }
        }
        return;
    }
    if (b->unkEC & 1) {
        b->unk70 &= ~0x800;
        b->unk74 |= 4;
        if (b->unk8A & 1) {
            b->unk74 |= 0x2000000;
        } else {
            b->unk74 &= 0xFDFFFFFF;
        }
    }
    if (b->unkEC & 8) {
        b->unk70 &= ~0x800;
        b->unk74 |= 2;
    }
    if (b->unkEC & 0x10) {
        func_800EB6D4(b, 0x70);
        b->unk84 |= 1;
        return;
    }
    if (!func_801227A4(a, a, b, 0)) {
        func_800EB730(b, 0x2D);
    }
}
