#include "common.h"

#ifdef TARGET_PC
/* PC: the records of D_8014B730 are port_decls.h's SceneQuad, whose node takes more room on the PC. */
typedef SceneQuad Slot;
#else
typedef struct {
    u8 pad0[0x160];
    s16 unk160;
    s16 unk162;
    s16 unk164;
    s16 unk166;
    s16 unk168;
    s16 unk16A;
    s16 unk16C;
    s16 unk16E;
    s16 unk170;
    s16 unk172;
    s32 unk174;
} Slot;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014B730 */
extern Slot D_8014B730[32];
#endif

/* func_8011B6A8_ovl2 - name: startSceneQuad(x, y, z, angle, speed, rise, scale, size)
 *
 * Starts the first free quad of D_8014B730 with the given values; returns -1, or 0 when all 32 are in use.
 */
s32 func_8011B6A8_ovl2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Slot *p;
    s32 i;

    for (i = 0, p = D_8014B730; i < 32; i++, p++) {
        if (p->unk160 < 0) {
            break;
        }
    }
    if (i >= 32) {
        return 0;
    }
    p->unk170 = arg1 * 6;
    p->unk160 = 0;
    p->unk166 = arg4;
    p->unk162 = arg5;
    p->unk16C = arg0;
    p->unk16E = arg2;
    p->unk172 = arg3;
    p->unk168 = 0x320;
    p->unk16A = arg7;
    p->unk164 = arg6;
    p->unk174 = 0;
    return -1;
}
