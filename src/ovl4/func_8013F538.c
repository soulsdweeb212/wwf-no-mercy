#include "common.h"

extern void func_80141880(void *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4(void *, int);
#endif
extern int func_800EDACC(void *, void *, int);

int func_8013F538(char *arg0) {
    char *p;
    if (*(int *)(arg0 + 0x14) == 0) return 0;
    p = *(char **)(arg0 + 0x2C);
    if (*(u16 *)(p + 0x82) & 0x400) return 0;
    if (func_800EDACC(p, *(void **)(arg0 + 0x30), 0x5E) == 0) {
        func_800EB6D4(*(void **)(arg0 + 0x2C), 0x1B);
        return 1;
    }
    func_80141880(*(void **)(arg0 + 0x2C), 0);
    func_800EB6D4(*(void **)(arg0 + 0x2C), 0x50);
    *(int *)(*(char **)(arg0 + 0x2C) + 0x18) = 3;
    *(int *)(*(char **)(arg0 + 0x2C) + 0x78) = 0x400000;
    return 1;
}
