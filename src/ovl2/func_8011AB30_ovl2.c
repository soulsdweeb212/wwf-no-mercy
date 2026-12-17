#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Src;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Pos;

void func_80024F84(s32, s32, s32, Pos *);
void func_80025674(s32, s32);
extern Src D_80130448[];

/* func_8011AB30_ovl2 - name: placeCamera(index)
 *
 * Takes place index of the table D_80130448 (four s16 each: x, y, z and an angle) and hands it to func_80024F84 for
 * wrestler slot 6 with animation 0x19, then func_80025674(0, 1) (inferred: the camera's place).
 */
void func_8011AB30_ovl2(s32 arg0) {
    Src *p = (Src *)(arg0 * 8 + (s32)D_80130448);
    Pos pos;

    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    pos.unk18 = p->w;
    pos.unkC = 0xC00;
    pos.unk10 = pos.unk14 = 0;
    func_80024F84(6, -1, 0x19, &pos);
    func_80025674(0, 1);
}
