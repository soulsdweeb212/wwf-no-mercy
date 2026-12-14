#include "common.h"

extern int func_8012E0DC(int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
extern int func_8012E13C(int, int);
#endif
extern s16 func_8012E1B4(int);
extern int func_8012E294(int, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
extern int func_8012ED34(float, float);
#endif

int func_801202F4(char *arg0) {
#ifdef TARGET_PC
    char *q = SLOT_PTR(char, *(u32 *)(arg0 + 0x348)); /* PC: the field holds a 4-byte handle of the address */
#else
    char *q = *(char **)(arg0 + 0x348);
#endif
    int a, d;
    u32 f;
    a = func_8012E13C(func_8012ED34(*(float *)(q + 0x18), *(float *)(q + 0x20)), 0x800);
    d = func_8012E0DC(func_8012E294(a, *(int *)(arg0 + 0x10C)));
    f = (u32)*(int *)(arg0 + 0x74) >> 25;
    if ((f & 1 & (d < 0xE3)) || ((f ^ 1) & 1 & (d >= 0x71D))) {
        *(s16 *)(arg0 + 0xCC) = func_8012E1B4(a);
        return 1;
    }
    return 0;
}
