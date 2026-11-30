#include "common.h"

typedef struct {
    s16 unk0;
    s16 count;
    u16 ids[9];
} Team; /* 0x16 bytes */

void func_80121B5C_ovl5(s32 arg0, s32 *arg1, s32 *arg2, s32 arg3, Team *arg4) {
    s32 i;
    s32 j;
    s32 id = arg0 & 0x7FFF;

    for (i = 0; i < arg3; i++) {
        for (j = 0; j < arg4[i].count; j++) {
            if ((arg4[i].ids[j] & 0x7FFF) == id) {
                *arg1 = i;
                *arg2 = j;
                return;
            }
        }
    }
    *arg1 = 0;
    *arg2 = 0;
}
