#include "common.h"

extern u8 D_80052D18[];
extern u16 D_8009FDEA;
extern s32 D_80084E54;
extern u8 D_80085510[];
extern u8 D_80088FF8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8008902C */
extern s32 D_8008902C;
#endif
extern u8 D_80088F11[][2];
struct W { u8 pad[0x14]; u32 *p; u8 pad2[0xC4]; };
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80088748 and func_800105B4, and the code calls func_800D9AB0_ovl1 */
extern struct W D_80088748[];
u8 func_800D9AB0(s32, s16, s32);
void func_800105B4(void *, s32, s32);
#endif

s32 func_80025C48(s32 a);

/* func_80025BA8 - name: collectLockedItems()
 *
 * Builds the bit set D_8009FDEA from the 0x1F items of kind 5 of overlay 1's unlock tables
 * (func_800D9AB0_ovl1(5, i, 0)): items that are not in the table are skipped; for the others, one bit each in order,
 * set when the item is still locked.
 *
 * Worth knowing:
 *   - Called at the end of the front end (func_800DA26C_ovl1), while overlay 1 is loaded. "Unlock" is inferred.
 */
void func_80025BA8(void) {
    s32 n = 0;
    s32 i;
    D_8009FDEA = 0;
    for (i = 0; i < 0x1F; i++) {
#ifdef TARGET_PC
        /* PC: 0x800D9AB0 is overlay 1's function there, the only overlay with one at that address (pc_rules.md
         * 3.14). The N64 reads the low byte of its result. */
        u8 r = func_800D9AB0_ovl1(5, i, 0);
#else
        u8 r = func_800D9AB0(5, i, 0);
#endif
        if (r != 2) {
            if (r == 0) {
                D_8009FDEA |= 1 << n;
            }
            n++;
        }
    }
}


