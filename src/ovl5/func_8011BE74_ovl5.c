#include "common.h"

extern s16 D_80147950[];
#ifdef TARGET_PC
/* PC: the N64 C calls func_8003D7C0 and bcopy without declaring them; these are their definitions' types (port.h
 * renames bcopy port_bcopy). port_decls.h declares func_801084CC_ovl5. */
s32 func_8003D7C0(u8 *text);
void *bcopy(const void *src, void *dst, s32 len);
#else
u8 *func_801084CC_ovl5(s32);
#endif

static inline void copystr(u8 *dst, u8 *src) {
    bcopy(src, dst, func_8003D7C0(src) + 1);
}

void func_8011BE74_ovl5(s32 arg0, s32 arg1, u8 *arg2) {
#ifdef TARGET_PC
    /* PC: func_801084CC_ovl5 returns its Ovl5Resource, whose data starts at +8 on the N64. */
    u8 *p = func_801084CC_ovl5(D_80147950[arg0])->data;
#else
    u8 *p = func_801084CC_ovl5(D_80147950[arg0]) + 8;
#endif
    s32 count = *p;
    s32 i;
    s32 j;
    s32 n;
    u8 *name;
    u8 id;
    u8 a;
    u8 b;

    p += 2;
    for (i = 0; i < count; i++) {
        while (*p++ != 0) {
        }
        n = *p;
        p += 3;
        for (j = 0; j < n; j++) {
            id = *p++;
            name = p;
            while (*p != 0) {
                p++;
            }
            p++;
            a = *p++;
            b = *p++;
            if (id == arg1) {
                arg2[0] = i;
                arg2[1] = a;
                arg2[2] = b;
                copystr(arg2 + 3, name);
                return;
            }
        }
    }
    arg2[0] = -1;
    arg2[1] = 0;
    name = "ERROR";
    copystr(arg2 + 2, name);
}
