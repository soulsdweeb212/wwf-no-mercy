#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 and func_800DF3BC_ovl1 */
void func_80003BD0(s32 *, u16);
void *func_800DF3BC_ovl1(s32, s32);
#endif
void *func_80110698_ovl2(s32, s32);

/* func_80110820_ovl2 - name: getPicture(id)
 *
 * Gives the bytes of the picture resource id, or NULL for id 0 or an id past the last resource (0x4C02). A picture of
 * up to 0x830 bytes comes from overlay 2's small cache, one of up to 0x1830 bytes from its large cache
 * (func_80110698_ovl2), a bigger one from overlay 1's cache (func_800DF3BC_ovl1).
 *
 * Worth knowing:
 *   - The size tested is the resource's unpacked size, from func_80003BD0's descriptor (its +0x08).
 */
void *func_80110820_ovl2(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the descriptor is port.h's ResDesc, the four words that the N64 version reads as sp10. */
    ResDesc desc;
#else
    s32 sp10[4];
#endif

    if (arg0 == 0 || arg0 >= 0x4C03) {
        return NULL;
    }
#ifdef TARGET_PC
    /* PC: the same tests on the resource's unpacked size, by its field's name (sp10[2] on the N64). */
    func_80003BD0(&desc, arg0);
    if (desc.size < 0x831) {
        return func_80110698_ovl2(arg0, 0);
    }
    if (desc.size < 0x1831) {
        return func_80110698_ovl2(arg0, 1);
    }
#else
    func_80003BD0(sp10, arg0);
    if (sp10[2] < 0x831) {
        return func_80110698_ovl2(arg0, 0);
    }
    if (sp10[2] < 0x1831) {
        return func_80110698_ovl2(arg0, 1);
    }
#endif
    return func_800DF3BC_ovl1(arg0, 0);
}
