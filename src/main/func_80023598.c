#include "common.h"

extern s32 D_80084620[];
extern u8 D_80084000[];
extern u8 D_8005288C[];
extern u8 D_800528BC[];
s16 func_8000214C(void *, void *);
void func_80022098(void *);
void func_80001684(void *, s16);

typedef struct T_80023598 { u8 p0[0xC]; s32 f0c; void *f10; s32 *f14; } T;

s32 func_80023234(s32 i);

void func_800231A4(void);

void func_800230E4(void);

/* func_80023598 - name: attachVertexList(object, vertices, list, vertexCount)
 *
 * Makes an object draw a display list with vertices of its own (ones that are not in a model part):
 *   - object +0x1A = 0; object +0x0C = vertices.
 *   - setFirstWorkBlock (func_80001684) gives the object its work block, here with vertexCount.
 *   - The work block: +0x00 = 1; +0x2C = vertexCount and +0x2E = 0 (the first vertex); +0x30 = vertices; +0x34 = list.
 *
 * Terms:
 *   work block  the 0xB8-byte record that the renderer draws as one mesh (func_800016E4.c).
 *
 * Callers: func_80023E9C (setUpEffects: the four objects D_80088748, with the square D_80088ED0 and the list
 * D_80088AD0), func_8002365C (each frame of an effect sprite) and func_80025F40. attachModelPart (func_80010688) does
 * the same with a model part's vertices.
 */
void func_80023598(T *t, s32 a, s32 b, s16 c) {
    s32 *q;
    *((u8 *)t + 0x1A) = 0;
    t->f0c = a;
    func_80001684(t, c);
    q = t->f14;
    q[0] = 1;
    *(s16 *)((u8 *)q + 0x2C) = c;
    *(s16 *)((u8 *)q + 0x2E) = 0;
    q[0xC] = a;
    q[0xD] = b;
}
