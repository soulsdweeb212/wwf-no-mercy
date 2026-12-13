#include "common.h"

#ifdef TARGET_PC
/* PC: the second argument is the string that func_80007F94 appends. The N64 function does not name it: it never
 * writes a1, which func_80007F94 reads as its source. */
u8 *func_80007FB8(u8 *arg0, u8 *arg1) {
#else
s32 func_80007F94(u8 *);

u8 *func_80007FB8(u8 *arg0) {
#endif
    u8 *ptr;

    ptr = arg0;
    for (;;) {
        if (*ptr != 0) {
            ptr += 1;
        } else {
            break;
        }
    }
#ifdef TARGET_PC
    func_80007F94(ptr, arg1);
#else
    func_80007F94(ptr);
#endif
    return ptr;
}
