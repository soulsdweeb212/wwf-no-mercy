#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
void func_80003C94(s32 *, s32, void *);
#endif
extern s16 D_8010648C;
extern u8 *D_801526C0[16];
extern u8 *D_80152700;
extern s16 D_80152708[16];
extern s16 D_80152728[16];
extern u8 D_80152750[16][0x800];
extern u8 D_8015A750[];

/* func_8011B190_ovl2 - name: initSmallPictureCache()
 *
 * Empties overlay 2's cache of 16 small pictures (0x800 bytes each, D_80152750), loads resource 0xF7 into D_8015A750
 * and points D_80152700 at it, and sets D_8010648C.
 */
void func_8011B190_ovl2(void) {
#ifndef TARGET_PC /* on PC, func_80003C94 returns the descriptor that this buffer receives on the N64 */
    s32 sp10[4];
#endif
    s32 i;

    for (i = 0; i < 16; i++) {
        D_801526C0[i] = D_80152750[i];
        D_80152708[i] = 0;
        D_80152728[i] = i;
    }
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor (port.h's ResDesc), which the N64 caller gives a buffer for in a0;
     * nothing here reads it. */
    func_80003C94(0xF7, D_8015A750);
#else
    func_80003C94(sp10, 0xF7, D_8015A750);
#endif
    D_80152700 = D_8015A750;
    D_8010648C = 1;
}
