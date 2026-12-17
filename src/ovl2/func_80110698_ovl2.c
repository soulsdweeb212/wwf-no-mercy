#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
void func_80003C94(s32 *, u16, void *);
#endif
void func_80110620_ovl2(s32, s32);
extern u8 D_80143CA0[][0x830];
extern u8 D_80146DC0[][0x1830];
extern s16 D_8014B650[6];
extern s16 D_8014B65C[3];
extern s16 D_8014B662[6];
extern s16 D_8014B66E[3];

u8 *func_80110698_ovl2(s32 arg0, s32 arg1) {
#ifndef TARGET_PC /* on PC, func_80003C94 returns the descriptor that this buffer receives on the N64 */
    s32 sp10[4];
#endif
    u8 *p;
    s16 *tab;
    s16 *lru;
    s32 n;
    s32 i;

    if (arg1 != 0) {
        tab = D_8014B65C;
        lru = D_8014B66E;
        n = 3;
    } else {
        tab = D_8014B650;
        lru = D_8014B662;
        n = 6;
    }
    for (i = 0; i < n; i++) {
        if (tab[i] == arg0) {
            func_80110620_ovl2(i, arg1);
            if (arg1 != 0) {
                return D_80146DC0[i];
            }
            return D_80143CA0[i];
        }
    }
    if (arg1 != 0) {
        p = D_80146DC0[lru[n - 1]];
    } else {
        p = D_80143CA0[lru[n - 1]];
    }
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor (port.h's ResDesc), which the N64 caller gives a buffer for in a0;
     * nothing here reads it. */
    func_80003C94(arg0, p);
#else
    func_80003C94(sp10, arg0, p);
#endif
    tab[lru[n - 1]] = arg0;
    func_80110620_ovl2(lru[n - 1], arg1);
    return p;
}
