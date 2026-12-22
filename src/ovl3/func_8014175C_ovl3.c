#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens and their entries are port_decls.h's MenuScreen and MenuEntry, whose fields have the names of
 * this file's views. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    u8 pad50[0x10];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x10];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

void func_80141608_ovl3(s32, s32);
#ifdef TARGET_PC
/* PC: D_8015AA60 is no variable of its own: it is screen 32 of D_80158360. */
#define D_8015AA60 (D_80158360[32])
/* PC: D_80106640 and D_8010663E are no variables of their own: fields of overlay 1's PadRecord D_80106638 (D_80106640
 * +0x08 and D_8010663E +0x06). */
#define D_80106640 (D_80106638.unk8)
#define D_8010663E (D_80106638.pressed)
#else
extern Menu D_8015AA60;
extern u16 D_80106640;
extern u16 D_8010663E;
#endif
extern s32 D_8015B9E0;
extern s16 D_8015045C[]; /* pairs: lowest, end */

s32 func_8014175C_ovl3(void) {
    Menu *m = &D_8015AA60;
    Part *p = &m->unk14[m->unk4];
    s32 ret = -1;
    s32 old;
    s32 min;
    s32 max;

    if (m->unk4 >= 9) {
        if (D_80106640 & 0x800) {
            m->unk14[8].unk74 = 7;
        } else if (D_80106640 & 0x400) {
            m->unk14[8].unk74 = 0;
        }
        return ret;
    }
    old = p->unk74;
    min = D_8015045C[m->unk4 * 2];
    max = D_8015045C[m->unk4 * 2 + 1] - 1;
    if (D_80106640 & 0x800) {
        p->unk74--;
    } else if (D_80106640 & 0x400) {
        p->unk74++;
    } else if (p->unk60 == 0x510A) {
        if (D_8010663E & 0xF) {
            func_80141608_ovl3(D_8010663E, old);
            D_8015B9E0 = 0x405;
            ret = 0x20;
        }
    } else if (D_80106640 & 8) {
        p->unk74 -= 8;
    } else if (D_80106640 & 4) {
        p->unk74 += 8;
    }
    if (old != p->unk74) {
        if (p->unk74 < min) {
            p->unk74 = min;
        }
        if (p->unk74 > max) {
            p->unk74 = max;
        }
        if (m->unk4 >= 4) {
            if (p->unk74 - p->unk4C < 0) {
                p->unk4C = p->unk74;
            } else if (p->unk74 - p->unk4C > 6) {
                p->unk4C = p->unk74 - 7;
            }
            p->unk4E = p->unk4D = p->unk4C;
        }
        if (p->unk60 == 0x510A && (p->unk74 < 0 || p->unk74 >= 8)) {
            p->unk74 = -1;
        } else {
            ret = 0x20;
        }
        if (old != p->unk74) {
            D_8015B9E0 = 0x404;
        }
    }
    return ret;
}
