#include "common.h"

typedef struct Sub24 {
    char pad0[0x24];
    f32 unk24;
} Sub24;
typedef struct Item {
    char pad0[8];
    struct Item *unk8;
    char padC[8];
    Sub24 *unk14;
    u8 unk18;
    char pad19[0xC3];
} Item;
typedef struct Item34 {
    char pad0[0x34];
} Item34;
extern s16 D_8005004C[2][3];
extern u16 D_80050058[2][3];
extern s16 D_800500E8[];
extern u16 D_800500F0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007AC40, D_8007AFB0, D_8007B080 and D_8007B5A8 */
extern Item D_8007AC40[];
extern Item34 D_8007AFB0[];
extern Item D_8007B080[2][3];
extern Item34 D_8007B5A8[2][3];
#endif
extern s8 D_8007D78C;
extern u16 D_8007D79A;
extern u32 D_80097EC0;
extern u32 D_800A9950;
#ifdef TARGET_PC
/* PC: the type of func_80002268's definition (port_decls.h declares func_8000C58C and func_8000CA18). */
void func_80002268(void *);
#else
void func_80002268(Item *);
void func_8000C58C(Item *, Item34 *, s32, s32, s32, s32, Item *);
void func_8000CA18(Item34 *, s16, s16);
#endif
void func_8001B0B8(void);
void func_8001B190(u32);
void func_8001B1D8(u32);

/* func_8001E488 - name: arenaExtraPartsLoad()
 *
 * The first time (D_8007D79A is 0): makes four scene nodes D_8007AC40 (models D_800500E8, textures D_800500F0; work
 * block +0x24 = 70.0, 60.0 for the fourth) and two rows of three nodes D_8007B080 (models D_8005004C, textures
 * D_80050058; +0x24 = 20.0), and notes it in D_8007D79A. Later calls: when bit 0x100000 of D_800A9950 or bit 0x10000
 * of D_80097EC0 is set, hides the four (flag 0x80 at +0x18) and calls func_8001B1D8 for both rows; otherwise
 * func_8001B0B8 and func_8001B190 for both rows.
 *
 * Worth knowing:
 *   - Called by arenaRebuild (func_8001C62C). What the parts are is not known (inferred: the crowd).
 */
#ifdef TARGET_PC
/* PC: the nodes are port.h's SceneNode (Item on the N64: +0x08 next, +0x14 work block, whose f32 at +0x24 is
 * WorkBlock's unk24, +0x18 unk18) and the parts its ModelPart (Item34). port_decls.h declares D_8007B080 as its six
 * nodes; the N64 C reads them as two rows of three. */
void func_8001E488(void) {
    u32 i, j, k;
    u16 t;
    SceneNode *p;
    SceneNode *next;
    ModelPart *q;
    f32 f;

    if (D_8007D79A != 0) {
        if ((D_800A9950 & 0x100000) || (D_80097EC0 & 0x10000)) {
            for (i = 0; i < 4; i++) {
                D_8007AC40[i].unk18 |= 0x80;
            }
            func_80002268(D_8007AC40);
            for (i = 0; i < 2; i++) {
                func_8001B1D8(i);
                func_80002268(&D_8007B080[i * 3]);
            }
        } else {
            func_8001B0B8();
            i = 0;
            while (1) {
                func_8001B190(i);
                i++;
                if (i >= 2) {
                    break;
                }
            }
        }
    } else {
        p = D_8007AC40;
        q = D_8007AFB0;
        for (i = 0; i < 4; i++, p++, q++) {
            func_8000C58C(p, q, NULL, D_800500E8[i], NULL, NULL, p + 1);
            t = D_800500F0[i];
            func_8000CA18(q, t + 1, t);
            if (i == 3) {
                p->work->unk24 = 60.0f;
            } else {
                p->work->unk24 = 70.0f;
            }
        }
        p[-1].next = NULL;
        D_8007D78C = 0;
        func_80002268(D_8007AC40);
        f = 20.0f;
        for (i = 0; i < 2; i++) {
            p = &D_8007B080[i * 3];
            q = &D_8007B5A8[i][0];
            k = 0;
            for (j = 0; j < 3;) {
                next = p + 1;
                func_8000C58C(p, q, NULL, D_8005004C[i][j], NULL, NULL, next);
                j++;
                t = D_80050058[i][k];
                func_8000CA18(q, t + 1, t);
                k++;
                p->work->unk24 = f;
                q++;
                p = next;
            }
            p[-1].next = NULL;
            func_80002268(&D_8007B080[i * 3]);
        }
        D_8007D79A = 1;
    }
}
#else
void func_8001E488(void) {
    u32 i, j, k;
    u16 t;
    Item *p;
    Item *next;
    Item34 *q;
    f32 f;

    if (D_8007D79A != 0) {
        if ((D_800A9950 & 0x100000) || (D_80097EC0 & 0x10000)) {
            for (i = 0; i < 4; i++) {
                D_8007AC40[i].unk18 |= 0x80;
            }
            func_80002268(D_8007AC40);
            for (i = 0; i < 2; i++) {
                func_8001B1D8(i);
                func_80002268(D_8007B080[i]);
            }
        } else {
            func_8001B0B8();
            i = 0;
            while (1) {
                func_8001B190(i);
                i++;
                if (i >= 2) {
                    break;
                }
            }
        }
    } else {
        p = D_8007AC40;
        q = D_8007AFB0;
        for (i = 0; i < 4; i++, p++, q++) {
            func_8000C58C(p, q, 0, D_800500E8[i], 0, 0, p + 1);
            t = D_800500F0[i];
            func_8000CA18(q, t + 1, t);
            if (i == 3) {
                p->unk14->unk24 = 60.0f;
            } else {
                p->unk14->unk24 = 70.0f;
            }
        }
        p[-1].unk8 = NULL;
        D_8007D78C = 0;
        func_80002268(D_8007AC40);
        f = 20.0f;
        for (i = 0; i < 2; i++) {
            p = &D_8007B080[i][0];
            q = &D_8007B5A8[i][0];
            k = 0;
            for (j = 0; j < 3;) {
                func_8000C58C(p, q, 0, D_8005004C[i][j], 0, 0, next = p + 1);
                j++;
                t = D_80050058[i][k];
                func_8000CA18(q, t + 1, t);
                k++;
                p->unk14->unk24 = f;
                q++;
                p = next;
            }
            p[-1].unk8 = NULL;
            func_80002268(D_8007B080[i]);
        }
        D_8007D79A = 1;
    }
}
#endif
