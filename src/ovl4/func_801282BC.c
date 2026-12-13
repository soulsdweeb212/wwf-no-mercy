#include "common.h"

extern s16 func_80128328(void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_80131BD0 */
extern int func_80131BD0(void *, void *);
extern int func_8012E13C(int, int);
#endif
extern int func_8012C974(void *, void *, int, float, int);

int func_801281FC(char *arg0);

int func_801282BC(char *arg0, char *arg1) {
    if (*(s16 *)(arg0 + 0xB2) > *(s16 *)(arg0 + 0xD2)) {
        *(int *)(arg0 + 0x10C) = *(int *)(arg0 + 0x2C);
        return 1;
    }
    if (*(int *)(arg1 + 0x78) & 0x400) {
        func_80131BD0(arg0, arg0 + 0x288);
    }
    *(int *)(arg0 + 0x10C) = func_8012E13C(*(int *)(arg0 + 0x10C), *(int *)(arg0 + 0x298));
    return 0;
}
