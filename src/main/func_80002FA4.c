/* func_80002FA4 - name: sendMeshBatch(frame, field, first)
 *
 * Builds and sends one graphics task (a batch of drawing commands for the graphics chips): the meshes from number
 * first on that share its key, and returns the number after them. Only caller: the render thread func_80003138,
 * which calls it again until the frame's D_800619B4 meshes are all sent.
 *
 *     list = func_80002BB4(frame, first == 0);     start the list; the frame's first task also clears the screen
 *     key = D_80061D40[first]->key;
 *     next = func_800028B4(&list, field, first);   the meshes, each with matrix number field
 *     func_80002DE4(frame, list, next >= D_800619B4, (s16)key);    send it; the last task shows the picture, and a
 *     return next;                                                 key that is not 0 picks the F3DLX.Rej microcode
 *
 * Terms: a mesh here is a work block (func_800016E4), one drawable piece with its vertices and display list. The key
 * groups meshes that need the same microcode (the ropes have key 1, func_80021F38). field picks which of the two
 * matrices at +0x38 of each mesh is used; the render thread flips it every frame, so the game can write next frame's
 * matrix while this one's is drawn (inferred). */
#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80004148 and D_80062C20; this file uses none of these four */
s32 func_80004148(s16);
void bcopy(void *, s32, s16);
extern s32 D_80062DB0;
extern s32 D_80062C20;
#endif

#ifndef TARGET_PC /* on PC, declared below, with the types of its definition */
s16 func_800028B4(s32 *, s16, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80002BB4 */
s32 func_80002BB4(s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80002DE4 */
void func_80002DE4(s32, s32, s32, s16);
#endif
extern s16 D_800619B4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80061D40 */
extern s32 *D_80061D40[];
#endif

s16 func_80004B7C(s16 a, s16 b, s16 c);

#ifdef TARGET_PC
/* PC: the frame record and the display list are addresses, s32 on the N64. */
s16 func_800028B4(Gfx **, s16, s16);

s16 func_80002FA4(void *a, s16 b, s16 c) {
    Gfx *sp10;
#else
s16 func_80002FA4(s32 a, s16 b, s16 c) {
    s32 sp10;
#endif
    s32 t;
    s16 r;
    sp10 = func_80002BB4(a, c == 0);
#ifdef TARGET_PC
    t = D_80061D40[c]->key;
#else
    t = *D_80061D40[c];
#endif
    r = func_800028B4(&sp10, b, c);
    func_80002DE4(a, sp10, r >= D_800619B4, (s16)t);
    return r;
}
