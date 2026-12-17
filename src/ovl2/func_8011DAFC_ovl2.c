#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 5 uses 0x80150640 for a variable of its own; overlay 2's is D_80150640_ovl2. */
#define D_80150640 D_80150640_ovl2
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Info;

#ifdef TARGET_PC
/* PC: the records of D_80150640 are port_decls.h's SceneModel, whose node takes more room on the PC: unk18 is its
 * node's display list. */
typedef SceneModel Unk80150640;
#else
typedef struct {
    Info *unk0;
    u8 pad4[0x14];
    u8 *unk18;
    u8 pad1C[0xD0];
    s16 unkEC;
    s8 unkEE;
    u8 padEF[5];
} Unk80150640;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800173C0, D_8014E638 (a Gfx cursor), D_80150640_ovl2 and overlay 1's list
 * D_800F3DA0. func_8011CF50_ovl2 takes the cursor's address (it reads two parameters; the third that the N64 passes is
 * not read). */
void func_8011CF50_ovl2(Gfx **, Unk80150640 *, s32);
extern s32 D_801056CC;
#else
void func_800173C0(s16);
void func_8011CF50_ovl2(u8 **, Unk80150640 *, s32);
extern u8 D_800F3DA0[];
extern s32 D_801056CC;
extern u8 *D_8014E638;
extern Unk80150640 D_80150640[];
#endif
extern s16 D_801525B4;
extern s16 D_801525B6;

/* func_8011DAFC_ovl2 - name: buildSceneModelLists(arg0)
 *
 * Builds the display lists of the scene models in use into the buffer at D_8014E638 (func_8011CF50_ovl2), or gives
 * a model the empty list when it is off; then plays the sound one of them asked for (D_801525B6).
 */
void func_8011DAFC_ovl2(s32 arg0) {
    Unk80150640 *p;
    s32 i;

    D_801525B6 = -1;
    for (i = 0, p = D_80150640; i < D_801525B4; i++, p++) {
        if (p->unk0->unk0 == 0 || (D_801056CC < 0 && (p->unk0->unk2 & 0x20))) {
            p->unkEC = -1;
#ifdef TARGET_PC
            /* PC: the node's display list by its SceneNode name. */
            p->node.dl = D_800F3DA0;
#else
            p->unk18 = D_800F3DA0;
#endif
            p->unkEE = 1;
        } else {
#ifdef TARGET_PC
            /* PC: the node's display list by its name, as above. */
            p->node.dl = D_8014E638;
            p->unkEE = 0;
            func_8011CF50_ovl2(&D_8014E638, p, arg0);
#else
            p->unk18 = D_8014E638;
            p->unkEE = 0;
            func_8011CF50_ovl2(&D_8014E638, p, arg0);
#endif
            if (p->unkEC >= 0) {
                p->unkEC++;
            }
        }
    }
    if (D_801525B6 >= 0) {
        func_800173C0(D_801525B6);
    }
}
