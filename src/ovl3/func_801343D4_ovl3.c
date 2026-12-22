#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[8];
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

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
} Pad;

void func_800E2BE0_ovl1(s32);
void func_800E2CAC_ovl1(void);
s32 func_80134280_ovl3(Pad *);
void func_801342C0_ovl3(s32, s32, s32);
void func_80134314_ovl3(s32);
s32 func_800173C0(s32);
#ifdef TARGET_PC
/* PC: D_80159BC0 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80159BC0 (D_80158360[20])
#else
extern Menu D_80159BC0;
#endif
extern Pad D_8009EDA0[];
extern u16 D_80106646[];
extern s16 D_800457A4;
extern s32 D_800F2954;

s32 func_801343D4_ovl3(void) {
    s32 r = D_800457A4;
    s32 n = 4;
    s32 yes = 0;
    s32 i;
    s32 cur;
    s32 snd;
    s32 k;
    Part *p = D_80159BC0.unk14;
    u8 unused[0x10]; /* in the ROM's frame, never used (func_80134314 has the same) */

    for (i = 0; i < 4; i++, p++) {
        if (i >= D_800F2954) {
            p->unk62 = 1;
            n--;
        } else {
            cur = p->unk62;
            snd = -1;
            if (D_80106646[i] & 0xC00) {
                if (D_80106646[i] & 0x400) {
                    cur++;
                } else {
                    cur--;
                }
                if (cur < 0) {
                    cur = 9;
                }
                if (cur >= 10) {
                    cur = 0;
                }
            } else if ((D_8009EDA0[i].unk6 & 0x1000) || (cur <= 0 && (D_8009EDA0[i].unk6 & 0x4000))) {
                if (cur == 1) {
                    n -= 2;
                } else {
                    cur = 1;
                }
            } else {
                switch (cur) {
                case 0:
                    if (D_8009EDA0[i].unk6 & 0x8000) {
                        func_800E2BE0_ovl1(i);
                        snd = 0x403;
                    }
                    break;
                case 1:
                    n--;
                    if (D_8009EDA0[i].unk6 & 0xD000) {
                        n--;
                        if (D_8009EDA0[i].unk6 & 0x4000) {
                            yes++;
                        }
                    }
                    break;
                default:
                    k = func_80134280_ovl3(&D_8009EDA0[i]);
                    if (k >= 0) {
                        func_801342C0_ovl3(i, cur - 2, k);
                        snd = 0x405;
                    }
                    break;
                }
            }
            if (p->unk62 != cur) {
                p->unk62 = cur;
                snd = 0x401;
            }
            func_80134314_ovl3(i);
            if (snd >= 0) {
                func_800173C0(snd);
            }
        }
    }
    if (n < 0) {
        if (yes == 0) {
            func_800173C0(0x413);
            func_800E2CAC_ovl1();
        } else {
            func_800173C0(0x403);
        }
        r = 0x200;
    }
    return r;
}
