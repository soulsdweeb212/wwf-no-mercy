#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * lie further on; this file writes its field +0xEA, which has the same name there. ScenePicture's +0xEA is a u16
 * where this view has an s16; a store keeps the same 16 bits either way. */
typedef ScenePicture Unk80118DC0;
#else
typedef struct {
    u8 pad0[0xEA];
    s16 unkEA;
} Unk80118DC0;
#endif

/* func_80118DC0_ovl2 - name: fadePictureOut(picture, frame, start, length, lead)
 *
 * Sets a scene picture's alpha (+0xEA) for frame: fully shown (0xFF) from lead frames before start up to start, then
 * fading out over length frames, and 0 outside that time. Returns -1 while the picture shows, 0 when it does not.
 *
 * Terms:
 *   alpha   how solid the picture is drawn: 0 not at all, 0xFF fully.
 *
 * Worth knowing:
 *   - During the fade the alpha is (start + length - frame - 1) * (0x100 / length): it starts at 0x100 - 0x100 /
 *     length (0xE0 for length 8) and is 0 on the fade's last frame, which still returns -1.
 *   - Only func_801190D4_ovl2 calls it (length 8, lead 0 or 3).
 */
s32 func_80118DC0_ovl2(Unk80118DC0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 k;
    if (arg1 < arg2 - arg4 || arg1 >= arg2 + arg3) {
        arg0->unkEA = 0;
        return 0;
    }
    if (arg1 >= arg2) {
        k = arg1 + 1;
        arg0->unkEA = (arg2 + arg3 - k) * (0x100 / arg3);
        return -1;
    }
    arg0->unkEA = 0xFF;
    return -1;
}
