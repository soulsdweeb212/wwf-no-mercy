#include "common.h"

extern double D_80151650;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
extern int func_8012EC5C(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F000 */
extern float func_8012F000(int, void *, void *);
#endif
extern void func_8012EE4C(void *, float, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
extern void func_8012EE14(void *, void *, void *);
#endif
extern void func_800EBBB4(void *);
extern void func_800EBB28(void *, void *, void *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_8012ED34 */
extern int func_8012ED34(float, float);
extern int func_8012E13C(int, int);
#endif
extern int func_8012E294(int, int);

#ifdef TARGET_PC
/* PC: the field at +0x348 holds a handle. This gives the address behind it. */
static char *addr_348(char *a) {
    return SLOT_TO_PTR(*(u32 *)(a + 0x348));
}

#endif
void func_801351E4(char *a, int b, int c, float d) {
    float sp10[4];
    float sp20[4];
    float sp30[4];
    float t;
    char *p = a + 0x120;
#ifdef TARGET_PC
    t = func_8012F000(func_8012EC5C(addr_348(a), sp30), addr_348(a) + 0x18, p);
    func_8012EE4C(addr_348(a) + 0x18, d, sp10);
#else
    t = func_8012F000(func_8012EC5C(*(char **)(a + 0x348), sp30), *(char **)(a + 0x348) + 0x18, p);
    func_8012EE4C(*(char **)(a + 0x348) + 0x18, d, sp10);
#endif
    func_8012EE4C(sp10, D_80151650 - t / d, sp10);
    func_8012EE14(p, sp10, sp20);
    func_800EBBB4(a);
    sp20[1] = *(float *)(a + 0x100);
    func_800EBB28(a, a + 0xFC, sp20, b);
    {
#ifdef TARGET_PC
        char *q = addr_348(a);
#else
        char *q = *(char **)(a + 0x348);
#endif
        int r = func_8012E294(func_8012E13C(func_8012ED34(*(float *)(q + 0x18), *(float *)(q + 0x20)), c), *(int *)(a + 0x10C)) / b;
        *(s16 *)(a + 0xB2) = b;
        *(int *)(a + 0x298) = r;
    }
}
