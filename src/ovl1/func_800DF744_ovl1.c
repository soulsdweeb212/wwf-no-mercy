#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} S80003BD0;

s32 func_800007D4(s32);
void func_80003BD0(S80003BD0 *, s32);
void func_80003C94(S80003BD0 *, s32, s32);
extern Entry D_80104D30[];
extern Entry D_801056F0[];
extern s32 D_80105B70;
extern Entry D_80105EA8[];
extern s32 D_80106140;

/* func_800DF744_ovl1 - name: menuCacheLoad()
 *
 * Loads every resource that the three tables have claimed but not loaded: in the cache, into a new heap block of the
 * resource's size; in the second and third tables, into their rows of the blocks D_80106140 and D_80105B70. Clears
 * each one's "not loaded yet" flag. Stops at the first resource it cannot allocate or load.
 */
void func_800DF744_ovl1(void) {
    S80003BD0 sp10;
    S80003BD0 sp20;
    Entry *e;
    s32 i;

    for (e = D_80104D30, i = 0; i < 0x80; i++, e++) {
        if (e->unk0 != -1 && (e->unkC & 1)) {
            func_80003BD0(&sp10, e->unk0 & 0xFFFF);
            if (e->unk4 == 0) {
                e->unk4 = func_800007D4(sp10.c);
                if (e->unk4 == 0) {
                    break;
                }
                func_80003C94(&sp20, (u16)e->unk0, e->unk4);
                if (sp20.c == 0) {
                    break;
                }
                e->unkC &= ~1;
            }
        }
    }
    for (e = D_80105EA8, i = 0; i < 0x28; i++, e++) {
        if (e->unk0 != -1 && (e->unkC & 1)) {
            e->unk4 = D_80106140;
            if (i != 0) {
                e->unk4 = (s32)((u8 *)D_80106140 + 0x20) + i * 0x3C0;
            }
            func_80003C94(&sp20, (u16)e->unk0, e->unk4);
            if (sp20.c == 0) {
                break;
            }
            e->unkC &= ~1;
        }
    }
    for (e = D_801056F0, i = 0; i < 0x12; i++, e++) {
        if (e->unk0 != -1 && (e->unkC & 1)) {
            e->unk4 = D_80105B70;
            if (i != 0) {
                e->unk4 = D_80105B70 + i * 0x830;
            }
            func_80003C94(&sp20, (u16)e->unk0, e->unk4);
            if (sp20.c == 0) {
                break;
            }
            e->unkC &= ~1;
        }
    }
}
