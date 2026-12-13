#include "common.h"

typedef struct { s32 a, b, c, d; } Q;
#ifdef TARGET_PC
/* PC: the type of the definition (src/ovl4/func_800D9960.c), which returns nothing. The PC program links overlay 4
 * in, so the call reaches it by name. */
void func_800D9960(void);
#else
s32 func_800D9960();
#endif
void func_800007AC(Q q) {
    func_800D9960();
}
