#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
} Unk8014B6B8;

typedef struct {
    u8 pad0[0xC];
    s32 unkC[4];
} Unk8013046C;

extern Unk8013046C D_8013046C[];
extern Unk8014B6B8 D_8014B6B8[4];

/* func_8011A918_ovl2 - name: setWrestlerScripts(scene)
 *
 * Copies the four wrestler words of the scene's row of D_8013046C (+0x0C) into the path records of D_8014B6B8; a word
 * that holds a script's address also resets the script's step (-1) and frame count (0).
 */
void func_8011A918_ovl2(s32 arg0) {
    Unk8013046C *p = (Unk8013046C *)(arg0 * 0x1C + (s32)D_8013046C);
    Unk8014B6B8 *q;
    s32 i;

    for (i = 0, q = D_8014B6B8; i < 4; i++, q++) {
        s32 v = p->unkC[i];

        q->unk0 = v;
        if (v & 0x80000000) {
            q->unk14 = -1;
            q->unk16 = 0;
        }
    }
}
