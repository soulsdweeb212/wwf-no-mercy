#include "common.h"

extern s32 D_800435F4[];
extern s32 D_80057184;
void func_8000071C(s32 arg0);

struct A { s32 a, b, c, d, e, f; s8 g, h, i; };
void func_80038820(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 */
void func_80038AC0(void *, s32, s32, s32);
#endif
/* func_800015B4 - name: initSceneNode(node, type, x, y, z)
 *
 * Gets a scene node ready: its type at +0x18; +0x19, +0x1A and the six words +0x00 to +0x17 cleared (so it has no work
 * block yet, +0x14); its first matrix (+0x1C) a move to (x, y, z) (guTranslateF, func_80038AC0); and its other two
 * matrices (+0x5C, +0x9C) identity matrices (guMtxIdentF, func_80038820).
 *
 * Terms:
 *   scene node       a 0xDC-byte record of one thing in the 3D scene (port.h's SceneNode): its type, its work block
 *                    (+0x14) and three 4 by 4 matrices of floats.
 *   matrix           a table of 16 numbers that moves, turns or scales points.
 *   identity matrix  the matrix that leaves points as they are.
 *   work block       the 0xB8-byte record that the renderer draws as one mesh (func_800016E4.c).
 *
 * Worth knowing:
 *   - The C declares x, y and z as s32 and hands their bits on to guTranslateF, which reads them as floats. The callers
 *     pass floats (func_80023E9C declares this function with f32), and on the N64 all three travel in integer
 *     registers and on the stack either way, so the values arrive unchanged.
 *   - func_8000161C.c holds a stray declaration, initializeTransformNode, that describes this routine.
 * Usually followed by setFirstWorkBlock (func_80001684) and addToDrawList (func_8000161C). 27 callers in the main
 * program and the overlays.
 */
#ifdef TARGET_PC /* on PC, the parameters are the floats: docs/port.md, "port_decls.h" */
void func_800015B4(void *record, s8 arg1, f32 arg2, f32 arg3, f32 arg4) {
    /* PC: the record is port.h's SceneNode. port_decls.h declares it void *, because the callers have views of their
     * own. */
    SceneNode *node = record;

    node->unk18 = arg1;
    node->unk19 = 0;
    node->unk1A = 0;
    node->parent = NULL;
    node->child = NULL;
    node->next = NULL;
    node->vtx = NULL;
    node->dl = NULL;
    node->work = NULL;
    func_80038AC0(node->local, arg2, arg3, arg4);
    func_80038820(node->world);
    func_80038820(node->unk9C);
}
#else
void func_800015B4(struct A *arg0, s8 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0->g = arg1;
    arg0->h = 0;
    arg0->i = 0;
    arg0->a = 0;
    arg0->b = 0;
    arg0->c = 0;
    arg0->d = 0;
    arg0->e = 0;
    arg0->f = 0;
    func_80038AC0((s8 *)arg0 + 0x1C, arg2, arg3, arg4);
    func_80038820((s8 *)arg0 + 0x5C);
    func_80038820((s8 *)arg0 + 0x9C);
}
#endif

struct B { s32 a, b, c; s32 pad[0x1B-3+0]; };
struct E { s32 a, b, c, pad0[0x24/4-3], d, e; s16 f, g; s32 h, i; s32 pad[(0xB8-0x38)/4]; };
extern struct E *D_80060B90;
extern s16 D_800619B0;

