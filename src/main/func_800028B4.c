#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
typedef WorkBlock Mesh; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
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
#endif

u32 func_80034AE0(void *);
extern s16 D_80043610;
extern s16 D_800619B4;
extern Mesh *D_80061D40[];
extern u8 D_80062B68[][4][4];
extern u8 D_80062B88[][4][4];

#ifdef TARGET_PC
/* PC: a word is as wide as a pointer, so a 32-bit command word is cast to u32, and an address goes through DL_ADDR.
 * */
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define GFX_ADDR(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
#else
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#endif

/* Writes the commands that draw the meshes from D_80061D40[first] on that share its key, and returns the index after
 * them. For each mesh: its matrix mtxIdx as the RSP's whole transform (gSPForceMatrix: DC38000E and DB0C0000
 * 0x10000), then its vertices, at most 32 per G_VTX. Then for each mesh with a list: its primitive and environment
 * colours (D_80062B68 and D_80062B88, by its owner's colour) and a call of its list. */
s16 func_800028B4(Gfx **gfxp, s16 mtxIdx, s16 first) {
    u32 i;
    Mesh *m;
    s32 key;
#ifndef TARGET_PC /* on PC, addr is a pointer, declared where it is set */
    u32 addr;
#endif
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
#ifdef TARGET_PC
            GFX_ADDR((*gfxp)++, 0xDC38000E, m->mtx[mtxIdx]);
#else
            GFX((*gfxp)++, 0xDC38000E, (u32)(m->mtx[mtxIdx]) - 0x80000000);
#endif
            GFX((*gfxp)++, 0xDB0C0000, 0x10000);
#ifdef TARGET_PC
            /* PC: the vertices' address is a pointer, which DL_ADDR turns into a command word below. On the N64,
             * func_80034AE0 (osVirtualToPhysical) gives the physical address. */
            if (m->vtx != NULL) {
                u8 *addr = m->vtx;
#else
            if (m->vtx != NULL) {
                addr = func_80034AE0(m->vtx);
#endif
#ifdef TARGET_PC
                n = m->vtxCount;
                start = m->firstVtx;
#else
                n = m->count;
                start = m->start;
#endif
                while (n > 32) {
#ifdef TARGET_PC
                    GFX_ADDR((*gfxp)++, 0x01000000 | (32 << 12) | (((start + 32) & 0x7F) << 1), addr);
#else
                    GFX((*gfxp)++, 0x01000000 | (32 << 12) | (((start + 32) & 0x7F) << 1), addr);
#endif
                    start += 32;
                    n -= 32;
                    addr += 0x200;
                }
#ifdef TARGET_PC
                GFX_ADDR((*gfxp)++, 0x01000000 | ((n & 0xFF) << 12) | (((start + n) & 0x7F) << 1), addr);
#else
                GFX((*gfxp)++, 0x01000000 | ((n & 0xFF) << 12) | (((start + n) & 0x7F) << 1), addr);
#endif
            }
        }
        for (m = D_80061D40[i]; m != NULL; m = m->next) {
            if (m->dl != NULL) {
#ifdef TARGET_PC
                if (m->node->unk19 == 0) {
                    c = m->node->unk1A & 0xF;
#else
                if (m->owner->noColor == 0) {
                    c = m->owner->color & 0xF;
#endif
                    GFX((*gfxp)++, 0xFA000000,
                        (D_80062B68[D_80043610][c][0] << 24) | (D_80062B68[D_80043610][c][1] << 16) |
                            (D_80062B68[D_80043610][c][2] << 8) | D_80062B68[D_80043610][c][3]);
                    GFX((*gfxp)++, 0xFB000000,
                        (D_80062B88[D_80043610][c][0] << 24) | (D_80062B88[D_80043610][c][1] << 16) |
                            (D_80062B88[D_80043610][c][2] << 8) | D_80062B88[D_80043610][c][3]);
                }
#ifdef TARGET_PC
                GFX_ADDR((*gfxp)++, 0xDE000000, m->dl);
#else
                GFX((*gfxp)++, 0xDE000000, (u32)m->dl - 0x80000000);
#endif
            }
        }
    }
    return i;
}
