#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 5 uses 0x80150640 for a variable of its own; overlay 2's is D_80150640_ovl2. */
#define D_80150640 D_80150640_ovl2
#endif

#ifdef TARGET_PC
/* PC: the records of D_80150640 are port_decls.h's SceneModel, whose node takes more room on the PC: unk10 is its
 * node's next sibling and unk20 its node's flags (unk18). */
typedef SceneModel Spr;
#else
typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[0xD3];
} Spr;
#endif

typedef struct {
#ifdef TARGET_PC
    /* PC: a row of D_80132CC0 holds two addresses (its places and its sets of info records, func_8011D05C_ovl2), 8
     * bytes each, so the rows this file indexes are 16 bytes long. */
    void *unk0;
    void *unk4;
#else
    s32 unk0;
    s32 unk4;
#endif
} Unk80132CC0;

void func_8011B5E8_ovl2(void);
void func_8011B62C_ovl2(void);
s32 func_8011D05C_ovl2(Unk80132CC0 *, Spr *, s32, s32);
extern s32 D_800F5510;
extern Unk80132CC0 D_80132CC0[];
extern s32 D_8014E634;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150640_ovl2 */
extern Spr D_80150640[];
#endif
extern s16 D_801525B4;
extern s16 D_801525B8;
extern s16 D_801525BA;
extern s16 D_801525BC;

/* func_8011D2F8_ovl2 - name: setSceneModels(set, choice, extra)
 *
 * Fills the 32 scene models of D_80150640 from up to two lists of D_80132CC0 (func_8011D05C_ovl2), which set, choice
 * and extra pick, and hides the rest. A negative set turns the models off (D_8014E634 = -1).
 */
void func_8011D2F8_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    s32 a[2];
    s32 b[2];
    s32 c[2];
    Spr *p;
    s32 i;

    if (arg0 < 0) {
        D_8014E634 = -1;
        return;
    }
    a[0] = a[1] = -1;
    b[0] = b[1] = 0;
    c[0] = c[1] = 0;
    if (arg0 < 10) {
        if (arg2 >= 5) {
            a[1] = arg2 - 5;
        } else if (arg2 >= 0) {
            a[1] = arg0 + 0x14;
            b[1] = arg2;
        }
    } else if (arg0 < 0x14) {
        if (arg1 >= 0) {
            a[0] = arg0;
            if (arg1 == 2 || arg1 == 9) {
                b[0] = 1;
            }
        }
        if (arg2 >= 5) {
            a[1] = arg2 - 5;
        } else if (arg2 >= 0) {
            a[1] = arg0 + 10;
            b[1] = arg2;
            c[1] = -0xA28;
        }
    }
    func_8011B5E8_ovl2();
    if (a[0] < 0 && a[1] < 0) {
        D_801525BC = -1;
        D_8014E634 = -1;
        return;
    }
    p = D_80150640;
    D_8014E634 = 0;
    D_801525BA = 0;
    D_801525B8 = 1;
    D_801525BC = arg1;
    D_801525B4 = 0;
    for (i = 0; i < 2; i++) {
        if (a[i] >= 0) {
            p += func_8011D05C_ovl2(&D_80132CC0[a[i]], p, b[i], c[i]);
        }
    }
    for (i = D_801525B4; i < 32; i++, p++) {
#ifdef TARGET_PC
        /* PC: the node's fields by their SceneNode names; the N64 clears the next sibling's address as an s32. */
        p->node.unk18 |= 0x80;
        p->node.next = NULL;
#else
        p->unk20 |= 0x80;
        p->unk10 = 0;
#endif
    }
    if (D_800F5510 != 0) {
        func_8011B62C_ovl2();
    }
}
