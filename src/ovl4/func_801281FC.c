#include "common.h"

extern s16 func_80128328(void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_80131BD0 */
extern int func_80131BD0(void *, void *);
extern int func_8012E13C(int, int);
#endif
extern int func_8012C974(void *, void *, int, float, int);

#ifdef TARGET_PC
/* PC: the same code; the fields at 0x2C and 0x30 hold handles, which MAN turns into addresses. */
#define MAN(o) ((char *)SLOT_TO_PTR(*(u32 *)(arg0 + (o))))
int func_801281FC(char *arg0) {
    char *p = MAN(0x2C);
    if (*(s16 *)(p + 0xB2) >= *(s16 *)(p + 0xD2)) {
        *(int *)(p + 0x10C) = *(int *)(p + 0x2C);
        *(s16 *)(MAN(0x2C) + 0xB2) = func_80128328(MAN(0x2C), MAN(0x30));
        return 1;
    }
    func_80131BD0(p, p + 0x288);
    *(int *)(MAN(0x2C) + 0x10C) = func_8012E13C(*(int *)(MAN(0x2C) + 0x10C), *(int *)(MAN(0x2C) + 0x298));
    if (*(int *)(MAN(0x2C) + 0x78) & 0x800) {
        func_8012C974(MAN(0x2C), MAN(0x30), 0, 16.0f, 0xFFFFE);
    }
    p = MAN(0x2C);
    *(s16 *)(p + 0xB2) = *(s16 *)(p + 0xB2) + 1;
    return 0;
}
#else
int func_801281FC(char *arg0) {
    char *p = *(char **)(arg0 + 0x2C);
    if (*(s16 *)(p + 0xB2) >= *(s16 *)(p + 0xD2)) {
        *(int *)(p + 0x10C) = *(int *)(p + 0x2C);
        *(s16 *)(*(char **)(arg0 + 0x2C) + 0xB2) = func_80128328(*(char **)(arg0 + 0x2C), *(void **)(arg0 + 0x30));
        return 1;
    }
    func_80131BD0(p, p + 0x288);
    *(int *)(*(char **)(arg0 + 0x2C) + 0x10C) = func_8012E13C(*(int *)(*(char **)(arg0 + 0x2C) + 0x10C), *(int *)(*(char **)(arg0 + 0x2C) + 0x298));
    if (*(int *)(*(char **)(arg0 + 0x2C) + 0x78) & 0x800) {
        func_8012C974(*(void **)(arg0 + 0x2C), *(void **)(arg0 + 0x30), 0, 16.0f, 0xFFFFE);
    }
    p = *(char **)(arg0 + 0x2C);
    *(s16 *)(p + 0xB2) = *(s16 *)(p + 0xB2) + 1;
    return 0;
}

#endif
