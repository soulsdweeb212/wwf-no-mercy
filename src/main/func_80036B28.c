#include "common.h"

#ifdef TARGET_PC
/* PC: the type of func_8003D7E4's definition (memcpy: destination, source, bytes). */
u8 *func_8003D7E4(u8 *dst, u8 *src, s32 n);
#else
extern s32 func_8003D7E4();
extern s32 _Printf(s32 (*)(), s32, s32, void *);
#endif

/* func_80036B28 - name: proutSprintf(dst, src, n)
 *
 * _Printf's output function for sprintf: copies n characters to dst and returns the place after them.
 */
#ifdef TARGET_PC
/* PC: _Printf's output function for func_80036AD0 (sprintf): copies n characters to dst and returns the place after
 * them. The N64 C calls func_8003D7E4 with no arguments, and its own a0 to a2 reach it unchanged (no instruction
 * before the jal writes them); the PC passes them. dst and src are addresses, s32 on the N64. */
char *func_80036B28(char *dst, const char *src, s32 n) {
    func_8003D7E4((u8 *)dst, (u8 *)src, n);
    return dst + n;
}
#else
s32 func_80036B28(s32 a, s32 b, s32 c) {
    func_8003D7E4();
    return a + c;
}



#endif
