#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64. */
void func_8011FADC_ovl3(Gfx **arg0) {
    Range x; /* unused */
    Range y;
    Gfx *g;

    g = *arg0;
    *arg0 = g;
}
#else
void func_8011FADC_ovl3(s32 *arg0) {
    Range x; /* unused */
    Range y;
    s32 g;

    g = *arg0;
    *arg0 = g;
}
#endif
