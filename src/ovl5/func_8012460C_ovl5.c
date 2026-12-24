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
    u8 id;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x44];
} MoveRec; /* 0x50 bytes */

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

void func_801272A4_ovl5(MoveRec *, s32, s16 *);

void func_8012460C_ovl5(Scene *arg0) {
    s16 lists[5];
    MoveRec rec;
    s32 i;
    s32 j;
    s32 k;
    s32 slot;
    u8 flag;
    Move *tab = D_80148390;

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
        func_801272A4_ovl5(&rec, arg0->unk2F6[i], lists);
        (arg0->unk580 + slot)->value = rec.unkA;
        (arg0->unk580 + slot)->unk2 = 0;
        (arg0->unk580 + slot)->unk3 = 0;
        for (j = 0; j < 20; j++) {
            if (i == *(arg0->unk40E + j)) {
                (arg0->unk580 + slot)->unk4 = 1;
                break;
            }
        }
        if (j == 20) {
            (arg0->unk580 + slot)->unk4 = 0;
        }
    }
}
