#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the records of D_8014B730 are port_decls.h's SceneQuad, whose node takes more room on the PC: unk10 is its node's
 * display list and unk1C its matrix local. */
typedef SceneQuad Slot;
#else
typedef struct {
    u8 pad0[0x10];
    Gfx *unk10;
    u8 pad14[8];
    f32 unk1C[4][4];
    u8 pad5C[0x84];
    Gfx unkE0[2][8];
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
    f32 unk174;
} Slot;
#endif

void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
void func_8011B40C_ovl2(u8 *, s32);
void func_8011B738_ovl2(Gfx *, Slot *);
extern s32 D_80132DBC;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014B730 */
extern Slot D_8014B730[32];
#endif
extern u8 D_801525C0[4][0x40];

/* func_8011B83C_ovl2 - name: updateSceneQuads(frame, arg1, noDraw)
 *
 * Turns the four vertices of the quad buffers frame and frame + 2 (func_8011B40C_ovl2), then moves every quad in use
 * of D_8014B730 a step: grows it, lets it rise and fall, and unless noDraw fills its display list for this frame
 * and places its node.
 */
void func_8011B83C_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    f32 m[4][4];
    f32 x;
    f32 y;
    f32 z;
    Slot *p;
    Slot *q;
    Gfx *g;
    s32 i;
    f32 f;
    f32 a;

    D_80132DBC++;
    a = (D_80132DBC & 0x3FF) * 360 * (1.0 / 512);
    func_8011B40C_ovl2(D_801525C0[arg0], a);
    func_8011B40C_ovl2(D_801525C0[arg0 + 2], -a);
    for (i = 0, p = D_8014B730; i < 32; i++, p++) {
        if (p->unk160 >= 0) {
            p->unk160 += p->unk166;
            if (p->unk160 >= p->unk168) {
                p->unk160 = -1;
                p->unk174 = 0.0f;
            } else {
                q = p;
                p->unk174 = p->unk160 * 1.5 / p->unk168 + 0.5;
                p->unk162--;
                f = p->unk16A * p->unk174;
                p->unk170 += p->unk162 / 2;
                if (p->unk170 < f) {
                    p->unk170 = f;
                }
                if (arg2 == 0) {
                    g = p->unkE0[arg0];
                    func_8011B738_ovl2(&g[1], p);
                    f = p->unk16A * p->unk160 / p->unk168;
#ifdef TARGET_PC
                    /* PC: the node's display list by its SceneNode name. */
                    p->node.dl = g;
#else
                    p->unk10 = g;
#endif
                    if (p->unk172 == 0x800) {
                        x = p->unk16C;
                        x = p->unk16E;
                        y = p->unk170 / 6;
                    } else {
                        func_80035D50(m, 0.0f, p->unk172 * 360 / 2048, 0.0f, 1.0f, p->unk16C, p->unk170 / 6, p->unk16E);
                        func_80038B20(m, 0.0f, 0.0f, f * 4.0f, &x, &y, &z);
                    }
#ifdef TARGET_PC
                    /* PC: the node's matrix by its name, as above. */
                    func_80035D50(q->node.local, 0.0f, 0.0f, 0.0f, 1.0f, x, y, z);
#else
                    func_80035D50(q->unk1C, 0.0f, 0.0f, 0.0f, 1.0f, x, y, z);
#endif
                }
            }
        }
    }
}
