#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 n;
} Move;

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * lie further on; this file writes its fields +0xE0 and +0xE2, which have the same names and types there. */
typedef ScenePicture Unk80118C2C;
#else
typedef struct {
    u8 pad0[0xE0];
    s16 unkE0;
    s16 unkE2;
} Unk80118C2C;
#endif

typedef struct {
    u8 unk0;
    s8 unk1;
} Unk8016CDB8;

extern Move D_801311B4[];
extern Unk8016CDB8 *D_8016CDB8;

/* func_80118C2C_ovl2 - name: slidePictureByScene(picture, frame)
 *
 * Moves a scene picture along the straight line that the table D_801311B4 gives for the current scene: it finds the
 * table's row whose first two bytes equal the first two bytes of the scene's row (the row of D_8013046C that
 * D_8016CDB8 points at), and puts the picture's place (+0xE0, +0xE2) the share frame / n of the way from the row's
 * start (x0, y0) to its end (x1, y1). From frame n on, the picture stays at the end.
 *
 * Terms:
 *   scene picture   one of the four records of D_8015C908: a scene node, then the picture's own fields (its info
 *                   record at +0xDC, its place at +0xE0 and +0xE2, its size at +0xE4, its step at +0xE6).
 *   D_801311B4      rows of 0xC bytes: two bytes to match (u8, u8), x0, y0, x1, y1 (s16), n (u16, the frames the
 *                   move takes); a row whose n is 0 ends the table.
 *
 * Worth knowing:
 *   - Only func_801190D4_ovl2 calls it, for some scene kinds, right after func_80118D58_ovl2.
 *   - A scene with no row in the table leaves the place as it was.
 *   - The table's second byte is read unsigned and the scene row's second byte signed, so a table row whose second
 *     byte is 0x80 or more never matches (inferred: no row has one).
 */
void func_80118C2C_ovl2(Unk80118C2C *arg0, s32 arg1) {
    Move *p;

    for (p = D_801311B4; p->n != 0; p++) {
        if (p->unk0 == D_8016CDB8->unk0 && p->unk1 == D_8016CDB8->unk1) {
            if (arg1 < p->n) {
                arg0->unkE0 = p->x0 + (p->x1 - p->x0) * arg1 / p->n;
                arg0->unkE2 = p->y0 + (p->y1 - p->y0) * arg1 / p->n;
            } else {
                arg0->unkE0 = p->x1;
                arg0->unkE2 = p->y1;
            }
            break;
        }
    }
}
