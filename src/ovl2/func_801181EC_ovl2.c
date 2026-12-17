#include "common.h"

typedef struct {
    u8 unk0;
    s8 unk1;
    u16 unk2;
} Arg;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
void func_800DF3BC_ovl1(s32, s32);
#endif
extern s32 D_800F295C;
extern u16 D_8013111C[];
extern s16 D_8014B72C;
extern s32 D_8015CD4C;

/* func_801181EC_ovl2 - name: pickSceneMusic(when, scene)
 *
 * When the scene's flags have 0x800, finds its row in the table D_8013111C (four u16 a row: two codes, a time, a
 * value) and, while when is before the row's time, takes the row's value as the scene's music (D_8014B72C), or with
 * when = -3 asks overlay 1 to cache it (inferred: a song). Otherwise the music is -1 (none). D_8015CD4C keeps a copy.
 */
void func_801181EC_ovl2(s32 arg0, Arg *arg1) {
    u16 *p = D_8013111C;

    if (arg1->unk2 & 0x800) {
        for (; p[0] != 0; p += 4) {
            if (p[0] == arg1->unk0 && p[1] == arg1->unk1) {
                if (arg0 < p[2]) {
                    if (arg0 == -3) {
                        func_800DF3BC_ovl1(p[3], 0);
                    } else {
                        D_8014B72C = p[3];
                    }
                } else {
                    D_800F295C = 0;
                    D_8014B72C = -1;
                }
                break;
            }
        }
    } else {
        D_8014B72C = -1;
    }
    D_8015CD4C = D_8014B72C;
}
