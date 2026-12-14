#include "common.h"

extern void func_80141880(void *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4(void *, int);
#endif
extern int func_800EDACC(void *, void *, int);

#ifdef TARGET_PC
/* PC: the task's address fields hold handles. This gives the address behind the one at +off. */
static char *addr_at(char *rec, s32 off) {
    return SLOT_TO_PTR(*(u32 *)(rec + off));
}

#endif
int func_8013F538(char *arg0) {
    char *p;
    if (*(int *)(arg0 + 0x14) == 0) return 0;
#ifdef TARGET_PC
    p = addr_at(arg0, 0x2C);
#else
    p = *(char **)(arg0 + 0x2C);
#endif
    if (*(u16 *)(p + 0x82) & 0x400) return 0;
#ifdef TARGET_PC
    if (func_800EDACC(p, addr_at(arg0, 0x30), 0x5E) == 0) {
        func_800EB6D4(addr_at(arg0, 0x2C), 0x1B);
#else
    if (func_800EDACC(p, *(void **)(arg0 + 0x30), 0x5E) == 0) {
        func_800EB6D4(*(void **)(arg0 + 0x2C), 0x1B);
#endif
        return 1;
    }
#ifdef TARGET_PC
    func_80141880(addr_at(arg0, 0x2C), 0);
    func_800EB6D4(addr_at(arg0, 0x2C), 0x50);
    *(int *)(addr_at(arg0, 0x2C) + 0x18) = 3;
    *(int *)(addr_at(arg0, 0x2C) + 0x78) = 0x400000;
#else
    func_80141880(*(void **)(arg0 + 0x2C), 0);
    func_800EB6D4(*(void **)(arg0 + 0x2C), 0x50);
    *(int *)(*(char **)(arg0 + 0x2C) + 0x18) = 3;
    *(int *)(*(char **)(arg0 + 0x2C) + 0x78) = 0x400000;
#endif
    return 1;
}
