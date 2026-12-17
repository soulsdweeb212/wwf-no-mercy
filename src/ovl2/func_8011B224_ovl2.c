#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Light;

typedef struct Slot {
    s32 unk0;
    s32 unk4;
    struct Slot *unk8;
    u8 *unkC;
    u8 *unk10;
    Light *unk14;
    u8 unk18;
    u8 pad19[0xC7];
    Gfx unkE0[8];
    Gfx unk120[8];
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

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800015B4, this function, D_8014B730 (SceneQuad), overlay 1's list D_800F3DA0 and
 * nodes D_80105B80, and the list D_801312F0 by its own address. func_8000161C and func_80001684 take the types of
 * their definitions. */
void func_8000161C(void *arg0);
void func_80001684(void *object, s8 mode);
void bcopy(void *, void *, s32);
extern u8 D_80131230[];
extern u8 D_801525C0[4][0x40];
#else
void func_800015B4(Slot *, s32, f32, f32, f32);
void func_8000161C(Slot *);
void func_80001684(Slot *, s32);
void bcopy(void *, void *, s32);
extern u8 D_800F3DA0[];
extern Slot D_80105B80;
extern u8 D_80131230[];
extern u8 D_1312F0[];
extern Slot D_8014B730[32];
extern u8 D_801525C0[4][0x40];
#endif

/* func_8011B224_ovl2 - name: initSceneQuads(parent)
 *
 * Sets up the 32 quads of D_8014B730 as hidden children of parent, siblings in a row ending at D_80105B80, and builds
 * each one's two display lists (colour, four vertices of D_801525C0, the list D_1312F0); marks them free (+0x160 =
 * -1) and copies the quad's four vertices from D_80131230 into the four buffers of D_801525C0.
 *
 * Worth knowing:
 *   - The C takes parent as an s32 (an address); func_8011D640_ovl2 passes D_801055C0.
 */
#ifdef TARGET_PC
/* PC: the parent node is a pointer (port.h's SceneNode), which the N64 version takes in an s32 (func_8011D640_ovl2
 * passes D_801055C0); the quads are port_decls.h's SceneQuad, whose fields the N64 version reaches by their N64
 * offsets, and the addresses in the commands go in whole (port.h), as do the lists' own addresses. */
void func_8011B224_ovl2(SceneNode *parent) {
    f32 m[4][4];
    SceneQuad *p;
    s32 i;

    for (i = 0, p = D_8014B730; i < 32; i++, p++) {
        func_800015B4(&p->node, 6, 0.0f, 0.0f, 0.0f);
        p->node.vtx = D_80131230;
        p->node.dl = D_800F3DA0;
        func_80001684(&p->node, 1);
        func_8000161C(&p->node);
        p->node.unk18 |= 0x80;
        p->node.parent = parent;
        if (i < 31) {
            p->node.next = &p[1].node;
        } else {
            p->node.next = &D_80105B80[0];
        }
        p->node.work->unk24 = -256.0f;
        GW(&p->unkE0[0][0], 0xE7000000, 0);
        GW(&p->unkE0[0][1], 0xFA000000, 0);
        port_dl_write_addr(&p->unkE0[0][2], 0x01004008, D_801525C0[i & 2]); /* VTX: four vertices, slots 0 to 3 */
        port_dl_write_addr(&p->unkE0[0][3], 0xDE000000, D_801312F0); /* DL: call the list D_801312F0 */
        GW(&p->unkE0[0][4], 0xDF000000, 0);
        GW(&p->unkE0[1][0], 0xE7000000, 0);
        GW(&p->unkE0[1][1], 0xFA000000, 0);
        port_dl_write_addr(&p->unkE0[1][2], 0x01004008, D_801525C0[(i & 2) + 1]); /* VTX: four vertices, slots 0 to 3 */
        port_dl_write_addr(&p->unkE0[1][3], 0xDE000000, D_801312F0); /* DL: call the list D_801312F0 */
        GW(&p->unkE0[1][4], 0xDF000000, 0);
        p->unk160 = -1;
        p->unk170 = 0;
        p->unk162 = 0;
        p->unk166 = 0;
    }
    for (i = 0; i < 4; i++) {
        bcopy(D_80131230, D_801525C0[i], 0x40);
    }
}
#else
void func_8011B224_ovl2(s32 arg0) {
    f32 m[4][4];
    Slot *p;
    s32 i;

    for (i = 0, p = D_8014B730; i < 32; i++, p++) {
        func_800015B4(p, 6, 0.0f, 0.0f, 0.0f);
        p->unkC = D_80131230;
        p->unk10 = D_800F3DA0;
        func_80001684(p, 1);
        func_8000161C(p);
        p->unk18 |= 0x80;
        p->unk0 = arg0;
        if (i < 31) {
            p->unk8 = p + 1;
        } else {
            p->unk8 = &D_80105B80;
        }
        p->unk14->unk24 = -256.0f;
        GW(&p->unkE0[0], 0xE7000000, 0);
        GW(&p->unkE0[1], 0xFA000000, 0);
        GW(&p->unkE0[2], 0x01004008, D_801525C0[i & 2]);
        GW(&p->unkE0[3], 0xDE000000, D_1312F0);
        GW(&p->unkE0[4], 0xDF000000, 0);
        GW(&p->unk120[0], 0xE7000000, 0);
        GW(&p->unk120[1], 0xFA000000, 0);
        GW(&p->unk120[2], 0x01004008, D_801525C0[(i & 2) + 1]);
        GW(&p->unk120[3], 0xDE000000, D_1312F0);
        GW(&p->unk120[4], 0xDF000000, 0);
        p->unk160 = -1;
        p->unk170 = 0;
        p->unk162 = 0;
        p->unk166 = 0;
    }
    for (i = 0; i < 4; i++) {
        bcopy(D_80131230, D_801525C0[i], 0x40);
    }
}
#endif
