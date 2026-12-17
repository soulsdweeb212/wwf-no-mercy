#include "common.h"

extern s32 func_8003D7E4();
extern s32 _Printf(s32 (*)(), s32, s32, void *);

/* func_80036B28 - name: proutSprintf(dst, src, n)
 *
 * _Printf's output function for sprintf: copies n characters to dst and returns the place after them.
 */
s32 func_80036B28(s32 a, s32 b, s32 c) {
    func_8003D7E4();
    return a + c;
}



