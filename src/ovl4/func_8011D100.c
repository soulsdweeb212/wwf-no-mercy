#include "common.h"

typedef struct E {
    char pad0[8];
    s32 unk8;
    char padC[0x76];
    u16 unk82;
    char pad84[0x2A];
    s16 unkAE;
    s16 unkB0;
    char padB2[0x3C];
    u8 unkEE;
} E;
typedef struct EE {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x358 - 0x84];
} EE;
extern EE D_80159990[];

#ifdef TARGET_PC
s32 func_8011D100(void *arg0, u32 mode) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    E *e = arg0;
#else
s32 func_8011D100(E *e, u32 mode) {
#endif
    s16 ae;
    char pad[1];

    switch (mode) {
        case 0:
            e->unkB0 = 120;
            break;
        case 1:
            if (e->unkEE & 7) {
                return 0;
            }
            if (e->unk82 & 0x400) {
                return 0;
            }
            if (--e->unkB0 > 0) {
                return 0;
            }
            e->unkB0 = 120;
            if (!(e->unk82 & 3) && (D_80159990[e->unk8].unk82 & 3)) {
                e->unkAE -= 8;
                if (e->unkAE > 0) {
                    return 0;
                }
                e->unkAE = 1;
                break;
            }
            ae = e->unkAE;
            if (ae > 50) {
                e->unkAE = ae - 1;
            } else if (ae != 50) {
                if (ae > 30) {
                    e->unkAE = ae + 2;
                } else {
                    e->unkAE = ae + 3;
                }
            }
            break;
        case 2:
            if (!(e->unkEE & 7)) {
                return 0;
            }
            if (--e->unkB0 <= 0) {
                if (e->unkEE & 1) {
                    e->unkAE = 40;
                }
                if (e->unkEE & 2) {
                    e->unkAE = 70;
                }
                if (e->unkEE & 4) {
                    e->unkAE = 60;
                }
            } else {
                if (!(e->unkEE & 2)) {
                    return 0;
                }
                if (e->unkAE >= 100) {
                    return 0;
                }
            }
            e->unkB0 = 120;
            e->unkEE = 0;
            break;
        case 3:
            if (!(e->unkEE & 6)) {
                return 0;
            }
            e->unkB0 -= 60;
            break;
        case 4:
            e->unkB0 = 300;
            e->unkAE = 0;
            e->unkEE = 1;
            break;
        case 5:
            if (e->unkEE & 2) {
                e->unkB0 = 600;
                e->unkEE = 4;
                return 1;
            }
            break;
        case 7:
            e->unkAE = 50;
            e->unkB0 = 120;
            e->unkEE = 0;
            break;
    }
    return 0;
}
