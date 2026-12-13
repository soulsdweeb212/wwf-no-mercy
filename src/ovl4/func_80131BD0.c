#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
extern void func_8012EE14(s32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: both arguments are addresses, and the sums with arg0 are pointers. As on the N64, func_8012EE14 adds the vector
 * at arg1 to the one at arg0 + 0xFC and to the 19 from arg0 + 0x120 on. */
void func_80131BD0(void *arg0, void *arg1) {
    void *vec = (u8 *)arg0 + 0xFC;
    s32 i;
    s32 p;
    func_8012EE14(vec, arg1, vec);
    i = 1;
    p = 0x120;
    do {
        vec = (u8 *)arg0 + p;
        func_8012EE14(vec, arg1, vec);
        i++;
        p += 0xC;
    } while (i < 0x14);
}
#else
void func_80131BD0(s32 arg0, s32 arg1) {
    s32 i;
    s32 p;
    func_8012EE14(arg0 + 0xFC, arg1, arg0 + 0xFC);
    i = 1;
    p = 0x120;
    do {
        func_8012EE14(arg0 + p, arg1, arg0 + p);
        i++;
        p += 0xC;
    } while (i < 0x14);
}
#endif
