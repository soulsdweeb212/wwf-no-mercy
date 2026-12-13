#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 pad0[0x19];
    u8 noColor;
    u8 color;
} Owner;

typedef struct Mesh {
    s32 key;
    Owner *owner;
    struct Mesh *next;
    u8 padC[0x2C - 0xC];
    s16 count;
    s16 start;
    void *vtx;
    u8 *dl;
    u8 mtx[1][0x40];
} Mesh;

u32 func_80034AE0(void *);
extern s16 D_80043610;
extern s16 D_800619B4;
extern Mesh *D_80061D40[];
extern u8 D_80062B68[][4][4];
extern u8 D_80062B88[][4][4];

#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }

/* Writes the commands that draw the meshes from D_80061D40[first] on that share its key, and returns the index after
 * them. For each mesh: its matrix mtxIdx as the RSP's whole transform (gSPForceMatrix: DC38000E and DB0C0000
 * 0x10000), then its vertices, at most 32 per G_VTX. Then for each mesh with a list: its primitive and environment
 * colours (D_80062B68 and D_80062B88, by its owner's colour) and a call of its list. */
s16 func_800028B4(Gfx **gfxp, s16 mtxIdx, s16 first) {
    u32 i;
    Mesh *m;
    s32 key;
    u32 addr;
    u32 n;
    u32 start;
    s32 c;

    key = D_80061D40[first]->key;
    for (i = first; i < D_800619B4; i++) {
        m = D_80061D40[i];
        if (m->key != key) {
            break;
        }
        for (; m != NULL; m = m->next) {
            GFX((*gfxp)++, 0xDC38000E, (u32)(m->mtx[mtxIdx]) - 0x80000000);
            GFX((*gfxp)++, 0xDB0C0000, 0x10000);
            if (m->vtx != NULL) {
                addr = func_80034AE0(m->vtx);
                n = m->count;
                start = m->start;
                while (n > 32) {
                    GFX((*gfxp)++, 0x01000000 | (32 << 12) | (((start + 32) & 0x7F) << 1), addr);
                    start += 32;
                    n -= 32;
                    addr += 0x200;
                }
                GFX((*gfxp)++, 0x01000000 | ((n & 0xFF) << 12) | (((start + n) & 0x7F) << 1), addr);
            }
        }
        for (m = D_80061D40[i]; m != NULL; m = m->next) {
            if (m->dl != NULL) {
                if (m->owner->noColor == 0) {
                    c = m->owner->color & 0xF;
                    GFX((*gfxp)++, 0xFA000000,
                        (D_80062B68[D_80043610][c][0] << 24) | (D_80062B68[D_80043610][c][1] << 16) |
                            (D_80062B68[D_80043610][c][2] << 8) | D_80062B68[D_80043610][c][3]);
                    GFX((*gfxp)++, 0xFB000000,
                        (D_80062B88[D_80043610][c][0] << 24) | (D_80062B88[D_80043610][c][1] << 16) |
                            (D_80062B88[D_80043610][c][2] << 8) | D_80062B88[D_80043610][c][3]);
                }
                GFX((*gfxp)++, 0xDE000000, (u32)m->dl - 0x80000000);
            }
        }
    }
    return i;
}
