#include "common.h"

typedef struct N {
    struct N *unk0;
    s32 unk4;
    struct N *unk8;
    char padC[0xD0];
} N;
#ifndef TARGET_PC /* on PC, port_decls.h declares these: the nodes D_80077ED0, the model parts and the display lists */
extern N D_80077ED0[];
extern s32 D_8007BCB4;
extern char D_8007BCB8[];
extern s32 D_8007BFC4;
extern char D_8007BFC8[];
extern s32 D_8007BBAC;
extern char D_8007BBB0[];
extern s32 D_8007C098[2];
extern char D_8007C0A0[2][0x9C];
extern s32 D_8007C1D8[2];
extern char D_8007C1E0[2][0x1D4];
extern s32 D_8007C588[2];
extern char D_8007C590[2][0x478];
extern s32 D_8007CE80[2];
extern char D_8007CE90[2][0x478];
#endif
extern s16 D_8007D798;
extern u16 D_800500F8[];
extern u16 D_80050118[];
extern u16 *D_80050160[];
extern u16 *D_80050188[];
extern u8 D_800501B0[];
extern u16 D_800501BC[];
extern u16 *D_800501D4[];
extern u16 D_800501DC[];
extern u16 *D_80050218[];
extern u16 D_80050220[];
extern u16 *D_800502A4[];
extern u16 D_800502AC[];
extern u16 *D_80050330[];
extern u16 D_80050780[];
extern u16 *D_8005078C[];
#ifdef TARGET_PC
/* PC: the type of func_80002268's definition (port_decls.h declares the other three). */
void func_80002268(void *);
#else
void func_800105B4(void *, s32, s32);
s32 func_80010314(void *, u16 *, u16 *, s32);
void func_8001062C(N *, void *, s32, s32);
void func_80002268(N *);
#endif

/* func_8001D4D4 - name: arenaSetLoad(arena)
 *
 * Rebuilds the seven parts of the set hung under the node D_80077ED0 for arena: for each part it frees the model
 * group of the arena loaded before (func_800105B4; D_8007D798 says which), loads the new one (func_80010314) and gives
 * it to the part's node (func_8001062C), the nodes chained as siblings under D_80077ED0. Two parts depend on arena
 * (D_8007BFC8 and D_8007BBB0); the last four each load two versions and show the first. Then it updates the nodes'
 * matrices (func_80002268).
 *
 * Worth knowing:
 *   - Called by arenaRebuild (func_8001C62C). "Set" is inferred.
 */
#ifdef TARGET_PC
/* PC: the nodes are port.h's SceneNode (N on the N64: +0x00 parent, +0x08 next), the parts its ModelPart, and the
 * display lists that func_80010314 returns Gfx pointers (s32 on the N64). */
void func_8001D4D4(s32 arg0) {
    SceneNode *p;
    u32 i;
    s32 k;

    p = &D_80077ED0[1];
    func_800105B4(D_8007BCB8, D_8007BCB4, 0xF);
    D_8007BCB4 = func_80010314(D_8007BCB8, D_800500F8, D_80050118, 0xF);
    func_8001062C(p, D_8007BCB8, D_8007BCB4, 0);
    p->next = p + 1;
    p->parent = D_80077ED0;
    p++;
    func_800105B4(D_8007BFC8, D_8007BFC4, D_800501B0[D_8007D798]);
    k = (s16)arg0;
    D_8007BFC4 = func_80010314(D_8007BFC8, D_80050160[k], D_80050188[k], D_800501B0[k]);
    func_8001062C(p, D_8007BFC8, D_8007BFC4, 0);
    p->next = p + 1;
    p->parent = D_80077ED0;
    p++;
    func_800105B4(D_8007BBB0, D_8007BBAC, 5);
    D_8007BBAC = func_80010314(D_8007BBB0, D_80050780, D_8005078C[k], 5);
    func_8001062C(p, D_8007BBB0, D_8007BBAC, 0);
    p->next = p + 1;
    p->parent = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007C0A0[i], D_8007C098[i], 3);
        D_8007C098[i] = func_80010314(D_8007C0A0[i], D_800501BC, D_800501D4[i], 3);
    }
    func_8001062C(p, D_8007C0A0, D_8007C098[0], 0);
    p->next = p + 1;
    p->parent = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007C1E0[i], D_8007C1D8[i], 9);
        D_8007C1D8[i] = func_80010314(D_8007C1E0[i], D_800501DC, D_80050218[i], 9);
    }
    func_8001062C(p, D_8007C1E0, D_8007C1D8[0], 0);
    p->next = p + 1;
    p->parent = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007C590[i], D_8007C588[i], 0x16);
        D_8007C588[i] = func_80010314(D_8007C590[i], D_80050220, D_800502A4[i], 0x16);
    }
    func_8001062C(p, D_8007C590, D_8007C588[0], 0);
    p->next = p + 1;
    p->parent = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007CE90[i], D_8007CE80[i], 0x16);
        D_8007CE80[i] = func_80010314(D_8007CE90[i], D_800502AC, D_80050330[i], 0x16);
    }
    func_8001062C(p, D_8007CE90, D_8007CE80[0], 0);
    p->next = NULL;
    p->parent = D_80077ED0;
    func_80002268(D_80077ED0);
}
#else
void func_8001D4D4(s32 arg0) {
    N *p;
    u32 i;
    s32 k;

    p = &D_80077ED0[1];
    func_800105B4(D_8007BCB8, D_8007BCB4, 0xF);
    D_8007BCB4 = func_80010314(D_8007BCB8, D_800500F8, D_80050118, 0xF);
    func_8001062C(p, D_8007BCB8, D_8007BCB4, 0);
    p->unk8 = p + 1;
    p->unk0 = D_80077ED0;
    p++;
    func_800105B4(D_8007BFC8, D_8007BFC4, D_800501B0[D_8007D798]);
    k = (s16)arg0;
    D_8007BFC4 = func_80010314(D_8007BFC8, D_80050160[k], D_80050188[k], D_800501B0[k]);
    func_8001062C(p, D_8007BFC8, D_8007BFC4, 0);
    p->unk8 = p + 1;
    p->unk0 = D_80077ED0;
    p++;
    func_800105B4(D_8007BBB0, D_8007BBAC, 5);
    D_8007BBAC = func_80010314(D_8007BBB0, D_80050780, D_8005078C[k], 5);
    func_8001062C(p, D_8007BBB0, D_8007BBAC, 0);
    p->unk8 = p + 1;
    p->unk0 = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007C0A0[i], D_8007C098[i], 3);
        D_8007C098[i] = func_80010314(D_8007C0A0[i], D_800501BC, D_800501D4[i], 3);
    }
    func_8001062C(p, D_8007C0A0, D_8007C098[0], 0);
    p->unk8 = p + 1;
    p->unk0 = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007C1E0[i], D_8007C1D8[i], 9);
        D_8007C1D8[i] = func_80010314(D_8007C1E0[i], D_800501DC, D_80050218[i], 9);
    }
    func_8001062C(p, D_8007C1E0, D_8007C1D8[0], 0);
    p->unk8 = p + 1;
    p->unk0 = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007C590[i], D_8007C588[i], 0x16);
        D_8007C588[i] = func_80010314(D_8007C590[i], D_80050220, D_800502A4[i], 0x16);
    }
    func_8001062C(p, D_8007C590, D_8007C588[0], 0);
    p->unk8 = p + 1;
    p->unk0 = D_80077ED0;
    p++;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007CE90[i], D_8007CE80[i], 0x16);
        D_8007CE80[i] = func_80010314(D_8007CE90[i], D_800502AC, D_80050330[i], 0x16);
    }
    func_8001062C(p, D_8007CE90, D_8007CE80[0], 0);
    p->unk8 = 0;
    p->unk0 = D_80077ED0;
    func_80002268(D_80077ED0);
}
#endif
