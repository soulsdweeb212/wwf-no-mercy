#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose fields have other names than here. */
typedef SceneNode Item;
#define unk8 next
#define unk14 work
#else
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
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
typedef ModelPart Item34;
#else
typedef struct Item34 {
    char pad0[0x34];
} Item34;
#endif
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
extern s16 D_8005004C[2][3];
extern u16 D_80050058[2][3];
extern Vec3f D_800500B8[];
extern s16 D_800500E8[];
extern u16 D_800500F0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares these arrays; D_8007B080 is one row of six there */
extern Item D_8007AC40[];
extern Item34 D_8007AFB0[];
extern Item D_8007B080[2][3];
extern Item34 D_8007B5A8[2][3];
#endif
extern s8 D_8007D78C;
extern u16 D_8007D79A;
extern u32 D_80097EC0;
extern u32 D_800A9950;
void func_8000161C(Item *);
void func_80001684(Item *, s32);
void func_80002268(Item *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C548 and func_8000C58C */
void func_8000C548(Item *, Item34 *, s32, f32, f32, f32);
void func_8000C58C(Item *, Item34 *, s32, s32, s32, s32, Item *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CA18 */
void func_8000CA18(Item34 *, s16, s16);
#endif

void func_8001DB4C(void) {
    u32 i, j, k, m;
    u16 t;
    Item *p;
    Item *next;
    Item34 *q;
    f32 f;

    p = D_8007AC40;
    q = D_8007AFB0;
    if ((D_800A9950 & 0x100000) || (D_80097EC0 & 0x10000)) {
        i = 0;
        f = 0.0f;
        for (; i < 4; p++) {
            func_8000C548(p, q, 5, f, f, f);
            i++;
            q++;
            func_80001684(p, 0);
            func_8000161C(p);
            p->unk18 = 0x80;
            p->unk8 = NULL;
        }
        D_8007D78C = 3;
        for (i = 0; i < 2; i++) {
#ifdef TARGET_PC
            p = &D_8007B080[i * 3];
#else
            p = &D_8007B080[i][0];
#endif
            q = &D_8007B5A8[i][0];
            for (j = 0; j < 3; p++) {
                func_8000C548(p, q, 0, f, f, f);
                j++;
                q++;
                func_80001684(p, 0);
                func_8000161C(p);
                p->unk18 = 0x80;
                p->unk8 = NULL;
            }
        }
        D_8007D79A = 0;
    } else {
        for (i = 0; i < 4; i++, p++, q++) {
            func_8000C548(p, q, 5, D_800500B8[i].x, D_800500B8[i].y, D_800500B8[i].z);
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
        f = 0.0f;
        for (i = 0; i < 2; i++) {
#ifdef TARGET_PC
            p = &D_8007B080[i * 3];
#else
            p = &D_8007B080[i][0];
#endif
            q = &D_8007B5A8[i][0];
            k = 0;
            m = 0;
            for (j = 0; j < 3;) {
                func_8000C548(p, q, 0, f, f, f);
                j++;
                func_8000C58C(p, q, 0, D_8005004C[i][k], 0, 0, next = p + 1);
                k++;
                t = D_80050058[i][m];
                func_8000CA18(q, t + 1, t);
                m++;
                p->unk14->unk24 = -10.0f;
                q++;
                p = next;
            }
            p[-1].unk8 = NULL;
#ifdef TARGET_PC
            func_80002268(&D_8007B080[i * 3]);
#else
            func_80002268(D_8007B080[i]);
#endif
        }
        D_8007D79A = 1;
    }
}
