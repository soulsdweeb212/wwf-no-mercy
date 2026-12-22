#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * lie further on; this file writes its fields +0xE6 and +0xE9, which have the same names and types there. */
typedef ScenePicture Unk80118D58;
#else
typedef struct {
    u8 pad0[0xE6];
    s16 unkE6;
    u8 unkE8;
    u8 unkE9;
} Unk80118D58;
#endif

/* func_80118D58_ovl2 - name: setPictureStep(picture, kind, frame, start, end)
 *
 * Sets a scene picture's step (+0xE6), the number its drawer reads: before start (or when start is 0) it is the frame
 * itself; between start and end it blinks between 0 and 1 (the frame's lowest bit); from end on it counts up from 2.
 * In the last two cases kind goes into bits 12 and up of the step. Eight frames after end, the picture's depth
 * (+0xE9) becomes 3.
 *
 * Terms:
 *   step   the field at +0xE6 of a scene picture; func_801111C0_ovl2, for one, takes bits 12 to 14 as the pair of
 *          texts to show and the low byte as how far they have come out.
 *
 * Worth knowing:
 *   - Only func_801190D4_ovl2 calls it, with kind 0, 1, 3 or 4.
 *   - That +0xE9 is a depth is inferred (func_801190D4_ovl2 compares it with D_8015CD8C to choose how the picture is
 *     drawn).
 */
void func_80118D58_ovl2(Unk80118D58 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg3 == 0 || arg2 < arg3) {
        arg0->unkE6 = arg2;
    } else if (arg2 >= arg4) {
        arg0->unkE6 = (arg2 - arg4 + 2) | (arg1 << 12);
        if (arg2 - arg4 >= 8) {
            arg0->unkE9 = 3;
        }
    } else {
        arg0->unkE6 = (arg2 & 1) | (arg1 << 12);
    }
}
