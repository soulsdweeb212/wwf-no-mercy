#include "common.h"

void func_80004EE8(void);

/* Only calls func_80004EE8. */
void func_800E3944_ovl1(void) {
    func_80004EE8();
}
