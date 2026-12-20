#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80004148 (it takes an s32) and D_80062C20, the address of the flash save image (an
 * s32 on the N64); bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). */
void *bcopy(const void *, void *, s32);
/* PC: D_80062DB0 is the bytes of the page read, port_decls.h's FlashPage D_80062DA8 (docs/port.md, "Names inside
 * other objects"); the N64 text takes its address. */
#define D_80062DB0 D_80062DA8.data.bytes[0]
#else
s32 func_80004148(s16);
void bcopy(void *, s32, s16);
extern s32 D_80062DB0;
extern s32 D_80062C20;
#endif

s16 func_800028B4(s32 *, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80002BB4 and func_80002DE4 */
s32 func_80002BB4(s32, s32);
void func_80002DE4(s32, s32, s32, s16);
#endif
extern s16 D_800619B4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80061D40 */
extern s32 *D_80061D40[];
#endif

/* func_80004B7C - name: flashLoadChunk(page, chunk, size)
 *
 * Reads flash page `page` (func_80004148) and copies its bytes (up to 0x78) into chunk `chunk` of the save image.
 * Returns func_80004148's result: 0, or -1 when the page did not read back with its checksum.
 */
s16 func_80004B7C(s16 a, s16 b, s16 c) {
    s32 r;
    s16 n = c;
    r = func_80004148(a);
    if (r != -1) {
        if (c >= 0x79) {
            n = 0x78;
        }
        if (n > 0) {
            bcopy(&D_80062DB0, D_80062C20 + b * 0x78, n);
        }
    }
    return r;
}

