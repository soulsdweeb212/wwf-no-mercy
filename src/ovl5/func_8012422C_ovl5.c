#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 name[0x5C];
    u8 unk5F;
    u8 unk60[4];
    u8 unk64;
    s16 slot;
} Move; /* 0x68 bytes */

extern Move D_80148390[];

typedef struct {
    s16 value;
    s8 unk2;
    s8 unk3;
    s8 unk4;
} Slot; /* 6 bytes */

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them: its page rows
 * and pointers are larger on the PC. The N64 view's unk40E runs up to the moves at +0x580, over the addresses at
 * +0x4BC and +0x4C0; the code uses its first 20 entries, so the PC's array ends there. unk580 is Ovl5Scene's moves. */
typedef struct {
    u8 pad0[0x52E];   /* N64 +0x000 */
    s16 unk2F6[0x8C]; /* N64 +0x2F6 */
    s8 unk40E[20];    /* N64 +0x40E */
    u8 pad422[0x16A]; /* N64 +0x422 */
    Slot unk580[1];   /* N64 +0x580 */
} Scene;
_Static_assert(offsetof(Scene, unk2F6) == OVL5_SCENE_PC_OFFSET(0x2F6) &&
                   offsetof(Scene, unk40E) == OVL5_SCENE_PC_OFFSET(0x40E) &&
                   offsetof(Scene, unk580) == OVL5_SCENE_PC_OFFSET(0x580) &&
                   offsetof(Scene, unk580) == offsetof(Ovl5Scene, moves),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x2F6];
    s16 unk2F6[0x8C];
    s8 unk40E[0x172];
    Slot unk580[1];
} Scene;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section: it returns its Ovl5Resource) */
u8 *func_801084CC_ovl5(s16);
#endif

void func_8012422C_ovl5(Scene *arg0) {
    s16 lists[5];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 found;
    s32 count;
    s32 slot;
    u8 *p;
    u8 flag;
    u8 left;
    s32 hi;
    s32 lo;
    s16 value;
    Move *tab = D_80148390;

    for (i = 0; i < 20; i++) {
        arg0->unk40E[i] = -1;
    }
    count = 0;
    for (i = 0; i < 0x8B; i++) {
        slot = tab[i].slot;
        flag = tab[i].unk5F;
        lists[0] = tab[i].unk60[0];
        lists[1] = tab[i].unk60[1];
        lists[2] = tab[i].unk60[2];
        lists[3] = tab[i].unk60[3];
        lists[4] = 0;
        for (j = 0; j < 5; j++) {
            if (lists[j] == 0) {
                if (flag != 0) {
                    flag = 0;
                } else {
                    lists[j] = -1;
                }
            }
        }
        for (j = 1; j < 5; j++) {
            if (lists[j] == 0) {
                for (k = j; k > 0; k--) {
                    lists[k] = lists[k - 1];
                }
                lists[0] = 0;
                break;
            }
        }
        arg0->unk2F6[i] = -1;
        n = 0;
        found = 0;
        for (j = 0; (j < 5) & (found == 0); j++) {
            if (lists[j] != -1) {
#ifdef TARGET_PC
                /* PC: the resource's bytes start at +8 of the record on the N64. */
                p = func_801084CC_ovl5(lists[j] + 0x4B79)->data;
#else
                p = func_801084CC_ovl5(lists[j] + 0x4B79) + 8;
#endif
                left = *p++;
                while (left-- != 0) {
                    p += 9;
                    hi = *p++;
                    lo = *p++;
                    value = (hi << 8) | lo;
                    if (value == (arg0->unk580 + slot)->value || (arg0->unk580 + slot)->value == 0) {
                        arg0->unk2F6[i] = n;
                        found = 1;
                        if ((arg0->unk580 + slot)->unk4 != 0) {
                            if (count < 20) {
                                *(arg0->unk40E + count) = i;
                            }
                            count++;
                        }
                        break;
                    }
                    while (*p++ != 0) {
                    }
                    n++;
                }
            }
        }
        if (arg0->unk2F6[i] == -1) {
            arg0->unk2F6[i] = 0;
        }
    }
}
