#include "common.h"

typedef struct {
    s8 unk0;
    u8 unk1;
    s16 count;
    s16 ids[9];
} Team; /* 0x16 bytes */

#ifdef TARGET_PC
/* PC: port_decls.h declares Stable (this record, with u16 fields), func_8000A830 (it returns u8 *) and
 * func_800D9AB0_ovl1 (s32, of which it reads the low 16 bits). func_8003D7C0 counts a text's characters, which it only
 * compares with the 0 that ends it, so their sign does not matter. */
s32 func_8003D7C0(u8 *text);
#else
typedef struct {
    struct {
        s16 id;
        s16 costume;
    } members[9];
    s16 count;
    char name[0x12];
} Stable; /* 0x38 bytes */

s32 func_8003D7C0(char *);
char *func_8000A830(s16, s32);
u8 func_800D9AB0_ovl1(s32, s16, s32);
#endif
extern Stable D_800A9990[];
extern s32 D_80150638;
extern s32 D_8015063C;
extern s32 D_8016D9D4;
extern s32 D_8016D9E4;

s32 func_801214C8_ovl5(Team *arg0, u8 arg1, u8 arg2) {
    s32 i;
    s32 j;
    s32 count = 0;
    s16 n;
    s16 *src;
    s16 *dst;
    Team *team;
    Team *out;
    Stable *stable;

    if (D_8016D9D4 == 3) {
        n = 0xA01;
        arg0[0].unk0 = -1;
        arg0[0].count = 9;
        arg0[1].unk0 = -1;
        arg0[1].count = 9;
        for (i = 0; i < arg0[0].count; i++) {
            arg0[0].ids[i] = n;
            n++;
        }
        for (i = 0; i < arg0[0].count; i++) {
            arg0[1].ids[i] = n;
            n++;
        }
        count = 2;
    } else if (D_8016D9D4 == 6) {
        arg0[0].unk0 = D_8016D9E4;
        stable = &D_800A9990[D_8016D9E4];
        arg0[0].count = stable->count;
        for (i = 0; i < arg0[0].count; i++) {
            arg0[0].ids[i] = (D_800A9990[D_8016D9E4].members + i)->id;
        }
        count = 1;
    } else {
        for (i = 0; i < 12; i++) {
            stable = &D_800A9990[i];
            arg0[i].unk0 = i;
            arg0[i].count = stable->count;
            for (j = 0; j < arg0[i].count; j++) {
                arg0[i].ids[j] = (D_800A9990[i].members + j)->id;
            }
            count++;
        }
    }
    if (arg2 != 0) {
        for (i = 0; i < count; i++) {
            for (j = arg0[i].count; j < 9; j++) {
                arg0[i].ids[j] = -1;
            }
            arg0[i].count = 9;
        }
    }
    if (arg1 == 0) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < arg0[i].count; j++) {
                if (arg0[i].ids[j] != -1 && func_8003D7C0(func_8000A830(arg0[i].ids[j], 0)) == 0) {
                    arg0[i].ids[j] = -2;
                }
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            for (j = 0; j < arg0[i].count; j++) {
                if (arg0[i].ids[j] != -1 && func_8003D7C0(func_8000A830(arg0[i].ids[j], 0)) == 0) {
                    arg0[i].ids[j] |= 0x8000;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < arg0[i].count; j++) {
            if (func_800D9AB0_ovl1(0, arg0[i].ids[j], 0) == 0) {
                arg0[i].ids[j] = -2;
            }
        }
    }
    if (D_80150638 != -1 || D_8015063C != -1) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < arg0[i].count; j++) {
                if (arg0[i].ids[j] == D_80150638 && D_8015063C == -1) {
                    arg0[i].ids[j] = -2;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        n = 0;
        src = arg0[i].ids;
        dst = src;
        for (j = 0; j < arg0[i].count; j++) {
            if (*src != -2) {
                *dst = *src;
                n++;
                dst++;
            }
            src++;
        }
        arg0[i].count = n;
    }
    n = 0;
    team = arg0;
    out = arg0;
    for (i = 0; i < count; i++) {
        if (team->count != 0) {
            *out = *team;
            n++;
            out++;
        }
        team++;
    }
    count = n;
    for (i = 0; i < count; i++) {
        for (j = 0; j < arg0[i].count; j++) {
            /* empty in the ROM */
        }
    }
    return count;
}
