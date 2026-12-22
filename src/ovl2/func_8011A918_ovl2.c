#include "common.h"

typedef struct {
#ifdef TARGET_PC
    /* PC: a number or a script's address (port_decls.h, scene_word_is_address), as wide as a pointer. */
    uptr unk0;
#else
    s32 unk0;
#endif
    u8 pad4[0x10];
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
} Unk8014B6B8;
#ifdef TARGET_PC
/* PC: the path record's layout on the PC (port/game_vars_devboot.tsv, D_8014B6B8): the step at +0x18, 0x20 bytes a
 * record. */
_Static_assert(offsetof(Unk8014B6B8, unk14) == 0x18 && sizeof(Unk8014B6B8) == 0x20,
               "Unk8014B6B8 follows D_8014B6B8's PC layout");
#endif

typedef struct {
    u8 pad0[0xC];
#ifdef TARGET_PC
    /* PC: numbers or scripts' addresses, as wide as a pointer (port_decls.h, scene_word_is_address). */
    uptr unkC[4];
#else
    s32 unkC[4];
#endif
} Unk8013046C;

extern Unk8013046C D_8013046C[];
extern Unk8014B6B8 D_8014B6B8[4];

/* func_8011A918_ovl2 - name: setWrestlerScripts(scene)
 *
 * Copies the four wrestler words of the scene's row of D_8013046C (+0x0C) into the path records of D_8014B6B8; a word
 * that holds a script's address also resets the script's step (-1) and frame count (0).
 */
void func_8011A918_ovl2(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the row by its index; the N64 computes its address from the row's 0x1C bytes. */
    Unk8013046C *p = &D_8013046C[arg0];
#else
    Unk8013046C *p = (Unk8013046C *)(arg0 * 0x1C + (s32)D_8013046C);
#endif
    Unk8014B6B8 *q;
    s32 i;

    for (i = 0, q = D_8014B6B8; i < 4; i++, q++) {
#ifdef TARGET_PC
        /* PC: the word is a number or a script's address, which the N64 tells by its sign bit (port_decls.h). */
        uptr v = p->unkC[i];

        q->unk0 = v;
        if (scene_word_is_address(v)) {
#else
        s32 v = p->unkC[i];

        q->unk0 = v;
        if (v & 0x80000000) {
#endif
            q->unk14 = -1;
            q->unk16 = 0;
        }
    }
}
