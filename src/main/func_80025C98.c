#include "common.h"

typedef struct { int flags; char p4[0x20]; f32 f24; } Sub;
typedef struct { void *f0; char p4[0x10]; Sub *f14; char p18[0xC4]; } Ent;
#ifdef TARGET_PC
/* PC: the records are port.h's and port_decls.h's types, as func_80023E9C, which builds them, declares them. D_80091F54
 * is the fourth node of D_80091CC0's first row (0x294 bytes in), and D_80091CC0's rows are 28 nodes (0x1810 bytes on
 * the N64); the PC reaches it through D_80091CC0 (port_decls.h, pc_rules.md 3.8). */
extern MeshRing D_800885E8[4];
extern MeshPart D_80088678[4];
extern TexPart D_800886B8[4];
extern ModelPool D_80088708[4];
#else
extern Ent D_80088278[];
extern char D_80091F54[];
#endif
extern s8 D_8008826F[];
#ifdef TARGET_PC
/* PC: D_80088270 is the second byte of D_8008826F's pairs of bytes, the wrestler's node that the effect hangs under
 * (func_80025F40 reads the pairs) (docs/port.md, "Names inside other objects"). */
#define D_80088270 (&D_8008826F[1])
#else
extern u8 D_80088270[];
#endif
#ifndef TARGET_PC /* on PC, declared above with their types */
extern char D_80088678[], D_800886B8[], D_80088708[], D_800885E8[];
#endif
extern u16 D_80052CEC[], D_80052D00[];
extern s16 func_80013FBC(s16, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D514 */
extern void func_8000D514(void *, void *, s16);
#endif
extern void func_8000D610(void *);
extern void func_8000D688(void *, s16, s16);
extern void func_8000DD30(void *);
extern void func_8000DEC4(void *, void *, void *, void *);
extern void func_8001092C(void *);

/* func_80025C98 - name: attachWrestlerEffect(slot, wrestler, kind)
 *
 * Shows effect object slot (0 to 3, D_80088278[slot]) on wrestler: points its parent at the wrestler's node
 * (D_80091F54 + wrestler * 0x1810), sets its work block's +0x24 to -12.0, and builds its mesh and material again: the
 * mesh D_80052D00[func_80013FBC(wrestler)] into D_80088678[slot] from the pool D_80088708[slot], the texture
 * D_80052CEC[kind] + 1 with the palette D_80052CEC[kind] into D_800886B8[slot], tied to the vertex ring
 * D_800885E8[slot] (func_8000DEC4). With wrestler -1, or kind 9 or more, it hides the object instead. Keeps wrestler
 * in D_8008826F[slot * 2] and the node number 3 in D_80088270[slot * 2], the pair's second byte: func_80025F40 reads
 * the pairs and gives the effect object the palette of that node of the wrestler's row of D_80091CC0.
 *
 * Terms:
 *   effect object   one of the four objects that setUpEffects (func_80023E9C) makes in D_80088278, with a vertex
 *                   ring, a pool, a mesh and a material each.
 *
 * Worth knowing:
 *   - What the effect is, is not known (inferred: something under the wrestler, as a shadow or a mark).
 */
#ifdef TARGET_PC
/* PC: e is a node of D_80088278 (port.h's SceneNode: +0x00 parent, +0x14 work block, whose first word holds the
 * flags and whose f32 at +0x24 is WorkBlock's unk24). The records of a, 16, 20, 16 and 36 bytes apart on the N64, are
 * entries of port_decls.h's MeshPart, TexPart, ModelPool and MeshRing arrays. */
void func_80025C98(s16 a, s16 b, s16 c) {
    SceneNode *e = &D_80088278[a];
    s16 row = b;       /* the row of D_80091CC0 that e hangs under, -1 for none (s7 on the N64) */
    MeshPart *mesh;
    TexPart *tex;
    ModelPool *pool;
    SceneNode *parent; /* the fourth node of that row (t) */
    u16 entryD00;      /* D_80052D00's entry for the row, func_8000D514's third argument (s3) */
    u16 entryCEC;      /* D_80052CEC's entry for c, func_8000D688's third argument (s2) */
    WorkBlock *work;   /* e's work block (p) */

    if ((u16)c >= 9) {
        row = -1;
    }
    if (row == -1) {
        e->work->key |= 0x80;
        e->parent = NULL;
        D_8008826F[a * 2] = -1;
        return;
    }
    e->work->key &= ~0x80;
    parent = &D_80091CC0[row][3];
    work = e->work;
    e->parent = parent;
    work->unk24 = -12.0f;
    entryD00 = D_80052D00[func_80013FBC(row, work)];
    mesh = &D_80088678[a];
    entryCEC = D_80052CEC[c];
    func_8000D610(mesh);
    tex = &D_800886B8[a];
    func_8000DD30(tex);
    pool = &D_80088708[a];
    func_8001092C(pool);
    func_8000D514(mesh, pool, entryD00);
    func_8000D688(tex, entryCEC + 1, entryCEC);
    func_8000DEC4(&D_800885E8[a], e, mesh, tex);
    D_8008826F[a * 2] = row;
    D_80088270[a * 2] = 3;
}
#else
void func_80025C98(s16 a, s16 b, s16 c) {
    Ent *e = &D_80088278[a];
    s16 s7 = b;
    char *s4, *s0, *s1;
    char *t;
    u16 s3, s2;
    Sub *p;
    if ((u16)c >= 9) s7 = -1;
    if (s7 == -1) {
        e->f14->flags |= 0x80;
        e->f0 = 0;
        D_8008826F[a * 2] = -1;
        return;
    }
    e->f14->flags &= ~0x80;
    t = D_80091F54 + s7 * 0x1810;
    p = e->f14;
    e->f0 = t;
    p->f24 = -12.0f;
    s3 = D_80052D00[func_80013FBC(s7, p)];
    s4 = D_80088678 + a * 16;
    s2 = D_80052CEC[c];
    func_8000D610(s4);
    s0 = D_800886B8 + a * 20;
    func_8000DD30(s0);
    s1 = D_80088708 + a * 16;
    func_8001092C(s1);
    func_8000D514(s4, s1, s3);
    func_8000D688(s0, s2 + 1, s2);
    func_8000DEC4(D_800885E8 + a * 36, e, s4, s0);
    D_8008826F[a * 2] = s7;
    D_80088270[a * 2] = 3;
}
#endif
