#include "common.h"

typedef struct N { char pad0[8]; struct N *unk8; char padC[8]; void *unk14; u8 unk18; char pad19[0xC3]; } N;
extern u8 D_80050040[], D_80050044[], D_80050048[], D_80050064[], D_80050068[], D_8005006C[];
extern s16 D_80050070[], D_800500A0[], D_800500A8[], D_80050338[];
extern u16 D_80050084[], D_800500B0[], D_8005034C[];
extern u8 D_80050098[], D_8005009C[], D_80050348[], D_8005035C[], D_800507B4[], D_800507C4[];
#ifdef TARGET_PC
/* PC: port_decls.h declares the scene's nodes and model parts (port.h's SceneNode and ModelPart), their display
 * lists, and the functions that take them. D_800507D4 holds addresses, of each arena's textures (func_8001B548 names
 * it so); D_8007A298, D_8007A2A4, D_8007A2A8, D_8007AB30 and D_8007AB40 are fields of D_8007A290 and D_8007AB28,
 * which the PC reaches through them (pc_rules.md 3.8). */
extern u16 *D_800507D4[];
extern s32 D_8007D790, D_8007D7A0;
extern u32 D_80097EC0;
extern u16 D_8007D798, D_800A8968;
void func_8000161C(void *);
void func_80001684(void *, s8);
void func_80002268(void *);
void func_800030F4(void);
#else
extern s32 D_800507D4[];
extern N D_800785B0[];
extern u8 D_80079B30[], D_8007A048[], D_8007A080[], D_8007A228[], D_8007A370[], D_8007A9B8[], D_8007AC08[];
extern N D_8007A3B0[], D_8007AB28[], D_8007A290[];
extern s32 D_8007A044, D_8007A07C, D_8007A220, D_8007A36C, D_8007AB30, D_8007AC04, D_8007D790, D_8007D7A0;
extern u32 D_80097EC0;
extern s32 D_8007A298;
extern N *D_8007A2A4;
extern u8 D_8007A2A8;
extern u8 D_8007AB40;
extern u16 D_8007D798, D_800A8968;
void func_8000161C(void *);
void func_80001684(void *, s32);
void func_80002268(void *);
void func_800030F4(void);
void func_8000C58C(void *, void *, s32, s16, s32, s32, void *);
void func_8000CA18(void *, s16, s16);
void func_8000D3F8(void *, void *);
s32 func_80010314(void *, void *, void *, s32);
void func_800105B4(void *, s32, s32);
void func_8001062C(void *, void *, s32, s32);
void func_80010FD4(void *, f32);
void func_8001AEE0(s32);
#endif
#ifdef TARGET_PC
/* PC: the type of func_8001D4D4's definition (an s32 arena, s16 here). */
void func_8001D4D4(s32);
#else
void func_8001D4D4(s16);
#endif
void func_8001DA6C(s16);
void func_8001E488(void);

/* func_8001C62C - name: arenaRebuild(arena)
 *
 * Rebuilds the arena's scene for arena: frees and loads again its meshes and display lists (func_800105B4,
 * func_80010314), the 10 + 4 * 3 parts of the ring, the part shown with bit 0x100000 of D_80097EC0, and the seven
 * parts shown with bit 0x10000; then the entrance (func_8001DA6C) and the set (func_8001D4D4). func_8001B548 builds the
 * same scene the first time.
 */
#ifdef TARGET_PC
/* PC: the nodes are port.h's SceneNode and the model parts its ModelPart, both larger than on the N64, so the PC
 * steps through them by the types where the N64 steps by 0xDC and 0x34 bytes. The N64's offsets name these fields:
 * node +0x08 next, +0x14 work block (whose f32 at +0x24 is WorkBlock's unk24), +0x18 unk18, +0x1C local matrix. */
void func_8001C62C(s32 arg) {
    f32 f;
    SceneNode *node;
    ModelPart *part;
    s16 *meshes;
    s16 *meshesAlt;
    s16 *meshesPlain;
    u16 *palettes;
    u32 i;
    u32 k;
    s16 arg0;

    node = D_800785B0;
    f = 0.0f;
    func_800030F4();
    func_80010FD4(node[0].local, f); /* N64: node + 0x1C */
    func_80010FD4(node[2].local, f); /* N64: node + 0x1D4, the third node's matrix */
    func_80002268(node);
    func_8001E488();
    arg0 = arg;
    func_8001DA6C(arg0);
    func_8001D4D4(arg0);
    func_800105B4(&D_8007A048, D_8007A044, 1);
    part = D_80079B30;
    if (D_80097EC0 & 0x10000) {
        D_8007A044 = func_80010314(&D_8007A048, D_80050044, D_80050048, 1);
    } else {
        D_8007A044 = func_80010314(&D_8007A048, D_80050040, D_80050048, 1);
    }
    func_8001062C(node, &D_8007A048, D_8007A044, 0);
    node->next = node + 1;
    node = node + 1;
    func_800105B4(D_8007A080, D_8007A07C, 8);
    if (D_80097EC0 & 0x10000) {
        D_8007A07C = func_80010314(D_8007A080, D_800507C4, D_800507D4[arg0], 8);
    } else {
        D_8007A07C = func_80010314(D_8007A080, D_800507B4, D_800507D4[arg0], 8);
    }
    func_8001062C(node, D_8007A080, D_8007A07C, 0);
    node->next = node + 1;
    node = node + 1;
    func_800105B4(D_8007A228, D_8007A220, 2);
    if (D_80097EC0 & 0x10000) {
        D_8007A220 = func_80010314(D_8007A228, D_80050068, D_8005006C, 2);
    } else {
        D_8007A220 = func_80010314(D_8007A228, D_80050064, D_8005006C, 2);
    }
    func_8001062C(node, D_8007A228, D_8007A220, 0);
    part += 3; /* N64: 0x9C bytes, three model parts */
    palettes = D_80050084;
    meshes = D_80050070;
    i = 0;
    node->next = node + 1;
    node = node + 1;
    do {
        func_8000D3F8(node, part);
        func_8000C58C(node, part, NULL, *meshes, NULL, NULL, node + 1);
        meshes++;
        i++;
        func_8000CA18(part, *palettes + 1, *palettes);
        palettes++;
        part++;
        node->unk18 = node->unk18 & 0x7F;
        node++;
    } while (i < 0xA);
    i = 0;
    do {
        /* PC: the N64 walks two more pointers beside node, to its byte at +0x18 and to the next node; the PC reaches
         * both through node. */
        k = 0;
        palettes = D_800500B0;
        meshesPlain = D_800500A0;
        meshesAlt = D_800500A8;
        do {
            func_8000D3F8(node, part);
            if (D_80097EC0 & 0x10000) {
                func_8000C58C(node, part, NULL, *meshesAlt, NULL, NULL, node + 1);
            } else {
                func_8000C58C(node, part, NULL, *meshesPlain, NULL, NULL, node + 1);
            }
            func_8000CA18(part, *palettes + 1, *palettes);
            if ((D_80097EC0 >> 16) & 1 & (k == 2)) {
                node->unk18 = node->unk18 | 0x80;
            } else {
                node->unk18 = node->unk18 & 0x7F;
            }
            palettes++;
            meshesPlain++;
            meshesAlt++;
            k++;
            node++;
            part++;
        } while (k < 3);
        i++;
    } while (i < 4);
    node[-1].next = NULL;
    if (D_8007A36C != NULL) {
        func_800105B4(&D_8007A370, D_8007A36C, 1);
        D_8007A36C = NULL;
    }
    node = &D_8007A290;
    if (D_80097EC0 & 0x100000) {
        D_8007A36C = func_80010314(&D_8007A370, D_80050098, D_8005009C, 1);
        func_8001062C(node, &D_8007A370, D_8007A36C, 0);
        func_8000161C(node);
        D_8007A290.work->unk24 = 0.0f; /* N64: D_8007A2A4, stored as the s32 0 */
        D_8007A290.next = NULL;        /* N64: D_8007A298 */
    } else {
        D_8007A290.next = NULL;        /* N64: D_8007A298 */
        D_8007A290.unk18 = 0x80;       /* N64: D_8007A2A8 */
    }
    if (D_8007AC04 != NULL) {
        node = D_8007A3B0;
        part = D_8007A9B8;
        i = 0;
        do {
            func_8000D3F8(node, part);
            i++;
            node++;
            part++;
        } while (i < 7);
        func_800105B4(&D_8007AC08, D_8007AC04, 1);
        D_8007AC04 = NULL;
    }
    i = 0;
    if (D_80097EC0 & 0x10000) {
        node = D_8007A3B0;
        part = D_8007A9B8;
        f = 200.0f;
        palettes = D_8005034C;
        meshes = D_80050338;
        do {
            func_8000C58C(node, part, NULL, *meshes, NULL, NULL, node + 1);
            meshes++;
            i++;
            func_8000CA18(part, *palettes + 1, *palettes);
            palettes++;
            func_8000161C(node);
            part++;
            node->work->unk24 = f;
            node++;
        } while (i < 7);
        node[-1].next = NULL;
        node = &D_8007AB28;
        part = &D_8007AC08;
        D_8007AC04 = func_80010314(part, D_80050348, D_8005035C, 1);
        func_8001AEE0(D_8007AC04);
        func_8001062C(node, part, D_8007AC04, 0);
        func_8000161C(node);
        D_8007AB28.next = NULL;  /* N64: D_8007AB30 */
        D_8007AB28.unk18 &= 0x7F; /* N64: D_8007AB40 */
        func_80002268(D_8007A3B0);
        func_80002268(node);
    } else {
        node = D_8007A3B0;
        do {
            func_80001684(node, 0);
            func_8000161C(node);
            i++;
            node->unk18 = 0x80;
            node->next = NULL;
            node++;
        } while (i < 7);
        D_8007AB28.next = NULL;  /* N64: D_8007AB30 */
        D_8007AB28.unk18 |= 0x80; /* N64: D_8007AB40 */
    }
    D_8007D790 = 0x19;
    D_8007D7A0 = 0;
    D_800A8968 = arg0;
    D_8007D798 = arg0;
}
#else
void func_8001C62C(s32 arg) {
    f32 f;
    N *s2;
    u8 *s3, *a1;
    s16 *s4, *s6, *s7;
    u16 *s5, *fp;
    u32 s1, s5i;
    u8 *s0;
    s16 arg0;

    s2 = D_800785B0;
    f = 0.0f;
    do {
        func_800030F4();
    } while (0);
    func_80010FD4((u8 *)s2 + 0x1C, f);
    func_80010FD4((u8 *)s2 + 0x1D4, f);
    func_80002268(s2);
    func_8001E488();
    arg0 = arg;
    func_8001DA6C(arg0);
    func_8001D4D4(arg0);
    func_800105B4(D_8007A048, D_8007A044, 1);
    s3 = D_80079B30;
    if (D_80097EC0 & 0x10000) {
        D_8007A044 = func_80010314(D_8007A048, D_80050044, D_80050048, 1);
    } else {
        D_8007A044 = func_80010314(D_8007A048, D_80050040, D_80050048, 1);
    }
    func_8001062C(s2, D_8007A048, D_8007A044, 0);
    s2->unk8 = s2 + 1;
    s2 = s2 + 1;
    func_800105B4(D_8007A080, D_8007A07C, 8);
    if (D_80097EC0 & 0x10000) {
        D_8007A07C = func_80010314(D_8007A080, D_800507C4, (void *)D_800507D4[arg0], 8);
    } else {
        D_8007A07C = func_80010314(D_8007A080, D_800507B4, (void *)D_800507D4[arg0], 8);
    }
    func_8001062C(s2, D_8007A080, D_8007A07C, 0);
    s2->unk8 = s2 + 1;
    s2 = s2 + 1;
    func_800105B4(D_8007A228, D_8007A220, 2);
    if (D_80097EC0 & 0x10000) {
        D_8007A220 = func_80010314(D_8007A228, D_80050068, D_8005006C, 2);
    } else {
        D_8007A220 = func_80010314(D_8007A228, D_80050064, D_8005006C, 2);
    }
    func_8001062C(s2, D_8007A228, D_8007A220, 0);
    s3 += 0x9C;
    s5 = D_80050084;
    s4 = D_80050070;
    s1 = 0;
    s2->unk8 = s2 + 1;
    s2 = s2 + 1;
    do {
        func_8000D3F8(s2, s3);
        func_8000C58C(s2, s3, 0, *s4, 0, 0, s2 + 1);
        s4++;
        s1++;
        func_8000CA18(s3, *s5 + 1, *s5);
        s5++;
        s3 += 0x34;
        s2->unk18 = s2->unk18 & 0x7F;
        s2++;
    } while (s1 < 0xA);
    s1 = 0;
    do {
        s5i = 0;
        s0 = (u8 *)s2 + 0x18;
        a1 = (u8 *)(s2 + 1);
        fp = D_800500B0;
        s7 = D_800500A0;
        s6 = D_800500A8;
        do {
            func_8000D3F8(s2, s3);
            if (D_80097EC0 & 0x10000) {
                func_8000C58C(s2, s3, 0, *s6, 0, 0, a1);
            } else {
                func_8000C58C(s2, s3, 0, *s7, 0, 0, a1);
            }
            func_8000CA18(s3, *fp + 1, *fp);
            if ((D_80097EC0 >> 16) & 1 & (s5i == 2)) *s0 = *s0 | 0x80;
            else *s0 = *s0 & 0x7F;
            fp++;
            s7++;
            s6++;
            s5i++;
            s0 += 0xDC;
            a1 += 0xDC;
            s2++;
            s3 += 0x34;
        } while (s5i < 3);
        s1++;
    } while (s1 < 4);
    s2[-1].unk8 = 0;
    if (D_8007A36C != 0) {
        func_800105B4(D_8007A370, D_8007A36C, 1);
        D_8007A36C = 0;
    }
    s2 = D_8007A290;
    if (D_80097EC0 & 0x100000) {
        s0 = D_8007A370;
        func_8001062C(s2, s0, D_8007A36C = func_80010314(s0, D_80050098, D_8005009C, 1), 0);
        func_8000161C(s2);
        *(s32 *)((u8 *)D_8007A2A4 + 0x24) = 0;
        D_8007A298 = 0;
    } else {
        D_8007A298 = 0;
        D_8007A2A8 = 0x80;
    }
    if (D_8007AC04 != 0) {
        s2 = D_8007A3B0;
        s3 = D_8007A9B8;
        s1 = 0;
        do {
            func_8000D3F8(s2, s3);
            s1++;
            s2++;
            s3 += 0x34;
        } while (s1 < 7);
        func_800105B4(D_8007AC08, D_8007AC04, 1);
        D_8007AC04 = 0;
    }
    s1 = 0;
    if (D_80097EC0 & 0x10000) {
        s2 = D_8007A3B0;
        s3 = D_8007A9B8;
        f = 200.0f;
        s5 = D_8005034C;
        s4 = D_80050338;
        do {
            func_8000C58C(s2, s3, 0, *s4, 0, 0, s2 + 1);
            s4++;
            s1++;
            func_8000CA18(s3, *s5 + 1, *s5);
            s5++;
            func_8000161C(s2);
            s3 += 0x34;
            *(f32 *)((u8 *)s2->unk14 + 0x24) = f;
            s2++;
        } while (s1 < 7);
        s2[-1].unk8 = 0;
        s2 = D_8007AB28;
        s3 = D_8007AC08;
        func_8001AEE0(D_8007AC04 = func_80010314(s3, D_80050348, D_8005035C, 1));
        func_8001062C(s2, s3, D_8007AC04, 0);
        func_8000161C(s2);
        D_8007AB30 = 0;
        D_8007AB40 &= 0x7F;
        func_80002268(D_8007A3B0);
        func_80002268(s2);
    } else {
        s2 = D_8007A3B0;
        do {
            func_80001684(s2, 0);
            func_8000161C(s2);
            s1++;
            s2->unk18 = 0x80;
            s2->unk8 = 0;
            s2++;
        } while (s1 < 7);
        D_8007AB30 = 0;
        D_8007AB40 |= 0x80;
    }
    D_8007D790 = 0x19;
    D_8007D7A0 = 0;
    D_800A8968 = arg0;
    D_8007D798 = arg0;
}
#endif
