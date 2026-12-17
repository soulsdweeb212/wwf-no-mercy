#include "common.h"

#ifdef TARGET_PC
/* PC: the tables' entries are addresses, s32 on the N64, and D_8007B8A0 is 15 of port.h's ModelPart, as func_8001D8EC
 * declares them. D_8007B7BC is the second of the two nodes D_8007B6E0 (port_decls.h), and D_8007B7C4 and D_8007B7D0
 * are its next and its work; the PC reaches them through D_8007B6E0 (pc_rules.md 3.8). */
extern void func_80002268(void *);
extern void *D_800507FC[];
extern void *D_80050824[];
extern s16 D_8005084C[];
extern ModelPart D_8007B8A0[15];
#else
extern void func_80002268(void *);
extern int func_80010314(void *, int, int, s16);
extern void func_800105B4(void *, int, s16);
extern void func_8001062C(void *, void *, int, int);
extern int D_800507FC[];
extern int D_80050824[];
extern s16 D_8005084C[];
extern void *D_8007B7BC[];
extern int D_8007B7C4;
extern char *D_8007B7D0;
extern int D_8007B898;
extern char D_8007B8A0[];
#endif
extern s16 D_8007D798;

/* func_8001DA6C - name: arenaEntranceLoad(arena)
 *
 * Frees the model group D_8007B8A0 of the arena loaded before (D_8007D798) and loads arena's (D_800507FC[arena], its
 * count D_8005084C[arena]); gives it to the node D_8007B7BC (D_8007B6E0's neighbour, 0xDC bytes on) with no sibling,
 * that node as its parent, and its work block's +0x24 = 8000.0; then updates the matrices from the parent
 * (func_80002268).
 *
 * Worth knowing:
 *   - Called by arenaRebuild (func_8001C62C). "Entrance" is inferred.
 */
#ifdef TARGET_PC
/* PC: q is the second node of D_8007B6E0 (port.h's SceneNode, 0xDC bytes on the N64) and p the first, which the
 * N64 finds 0xDC bytes before q. The display list is a Gfx pointer, an int on the N64. */
void func_8001DA6C(s16 arg0) {
    SceneNode *q;
    SceneNode *p;
    Gfx *r;
    func_800105B4(D_8007B8A0, D_8007B898, D_8005084C[D_8007D798]);
    q = &D_8007B6E0[1];
    r = func_80010314(D_8007B8A0, D_800507FC[arg0], D_80050824[arg0], D_8005084C[arg0]);
    D_8007B898 = r;
    func_8001062C(q, D_8007B8A0, r, 0);
    q->work->unk24 = 8000.0f; /* N64: D_8007B7D0's f32 at +0x24 */
    q->next = NULL;           /* N64: D_8007B7C4 */
    p = &D_8007B6E0[0];
    q->parent = p;
    func_80002268(p);
}
#else
void func_8001DA6C(s16 arg0) {
    void **q;
    void *p;
    int r;
    func_800105B4(D_8007B8A0, D_8007B898, D_8005084C[D_8007D798]);
    q = D_8007B7BC;
    r = func_80010314(D_8007B8A0, D_800507FC[arg0], D_80050824[arg0], D_8005084C[arg0]);
    D_8007B898 = r;
    func_8001062C(q, D_8007B8A0, r, 0);
    *(float *)(D_8007B7D0 + 0x24) = 8000.0f;
    D_8007B7C4 = 0;
    p = (char *)q - 0xDC;
    *q = p;
    func_80002268(p);
}
#endif
