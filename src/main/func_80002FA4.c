/* func_80002FA4: builds and sends one graphics task with the meshes from index first on that share its key, and
 * returns the index after them. Suggested name: sendMeshBatch(frame, field, first).
 *
 *     list = func_80002BB4(frame, first == 0);     the list's first commands; the first batch also sets the colour
 *                                                  image and clears the screen
 *     key = D_80061D40[first]->key;
 *     next = func_800028B4(&list, field, first);   the meshes, each with its matrix number field
 *     func_80002DE4(frame, list, next >= D_800619B4, (s16)key);    the last batch swaps buffers; a key that is not
 *     return next;                                                 0 picks the F3DLX.Rej microcode
 *
 * D_80061D40 holds the D_800619B4 meshes to draw (work blocks, func_800016E4). field picks which of the two matrices
 * at +0x38 of each mesh is used; the render thread func_80003138, the only caller, flips it every frame and sends
 * batches while fewer than two tasks are pending. */
#include "common.h"

s32 func_80004148(s16);
void bcopy(void *, s32, s16);
extern s32 D_80062DB0;
extern s32 D_80062C20;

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
