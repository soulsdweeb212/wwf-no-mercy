#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    void *unk0;
    u8 pad4[0xD8];
} Unk80105B90;

void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void func_800DE424_ovl1(Gfx **, s32, s16 *);
void func_8011B83C_ovl2(s32, s32, s32);
void func_8011DAFC_ovl2(s32, s32);
void func_8011DCD8_ovl2(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares the display lists D_800F3840 and D_800F3DA0 */
extern u8 D_800F3840[];
extern u8 D_800F3DA0[];
#endif
extern s32 D_800F5510;
#ifndef TARGET_PC /* on PC, D_801055DC is the matrix of the scene node D_801055C0 (port_decls.h) */
extern f32 D_801055DC[4][4];
#else
#define D_801055DC (D_801055C0.local)
#endif
extern s16 D_801056D4[4];
#ifndef TARGET_PC /* on PC, these are the display-list fields of the scene nodes D_80105B80 (port_decls.h) */
extern Unk80105B90 D_80105B90[3];
#endif
extern s32 D_8010612C;
extern s32 D_80132DC0;
extern s32 D_8014E634;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014E638 */
extern Gfx *D_8014E638;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014E640 as port.h's commands */
extern u8 D_8014E640[][0x1000];
#endif

/* func_8011E028_ovl2 - name: drawSceneFrame(frame)
 *
 * Builds this frame's display lists of the opening: picks this frame's buffer of D_8014E640, the models' lists
 * (func_8011DAFC_ovl2), the quads (func_8011B83C_ovl2), the light for the three nodes of D_80105B80, and averages the
 * light's brightness into D_801056D4[3]; then flips D_80132DC0.
 *
 * Worth knowing:
 *   - frame is D_800F2950, which func_800DAAE8_ovl1 passes to func_800DEC64_ovl1, which passes it on unchanged in a0
 *     (it is defined without parameters).
 */
void func_8011E028_ovl2(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the list to draw is a display list (port.h's Gfx). */
    Gfx *dl;
#else
    u8 *dl;
#endif
#ifndef TARGET_PC /* on PC, the loop below reaches each node as a SceneNode */
    Unk80105B90 *p;
#endif
    s32 i;

#ifdef TARGET_PC
    /* PC: this frame's buffer of D_8014E640, 0x200 of port.h's 16-byte commands (0x1000 bytes of 8-byte ones on the
     * N64). */
    D_8014E638 = D_8014E640[D_80132DC0];
#else
    D_8014E638 = (Gfx *)D_8014E640[D_80132DC0];
#endif
    if (D_8014E634 >= 0) {
        func_8011DAFC_ovl2(D_8010612C, arg0);
    }
    func_80035D50(D_801055DC, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    if (D_800F5510 != 0) {
        func_8011DCD8_ovl2(arg0);
    }
    func_8011B83C_ovl2(D_80132DC0, D_8010612C / 2 + 0x80, 0);
    dl = D_800F3DA0;
    if (D_8014E634 < -1) {
        dl = D_800F3840;
    }
#ifdef TARGET_PC
    /* PC: the N64's D_80105B90 is +0x10 of overlay 1's three scene nodes D_80105B80 (0xDC bytes apart there): each
     * node's display list, which the PC sets by its name. The list goes into the command by its address (DL_ADDR),
     * where GW's u32 cast would cut it. */
    for (i = 0; i < 3; i++) {
        SceneNode *node = &D_80105B80[i];
        if (i == 0) {
            node->dl = D_8014E638;
            func_800DE424_ovl1(&D_8014E638, 0xFF, D_801056D4);
            port_dl_write_addr(D_8014E638++, 0xDE000000, dl); /* DL: call the list dl */
            GW(D_8014E638++, 0xDF000000, 0);
        } else {
            node->dl = dl;
        }
    }
#else
    for (i = 0; i < 3; i++) {
        p = &D_80105B90[i];
        if (i == 0) {
            p->unk0 = D_8014E638;
            func_800DE424_ovl1(&D_8014E638, 0xFF, D_801056D4);
            GW(D_8014E638++, 0xDE000000, dl);
            GW(D_8014E638++, 0xDF000000, 0);
        } else {
            p->unk0 = dl;
        }
    }
#endif
    D_801056D4[3] = 0;
    if (D_801056D4[0] > 0x80) {
        D_801056D4[3] += D_801056D4[0] - 0x80;
    }
    if (D_801056D4[1] > 0x80) {
        D_801056D4[3] += D_801056D4[1] - 0x80;
    }
    if (D_801056D4[2] > 0x80) {
        D_801056D4[3] += D_801056D4[2] - 0x80;
    }
    if (D_801056D4[3] != 0) {
        D_801056D4[3] = (s16)(D_801056D4[3] * 2) / 3;
    }
    D_80132DC0 ^= 1;
}
