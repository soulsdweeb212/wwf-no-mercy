#include "common.h"

u8 *func_8010CC38_ovl2(void);
extern u8 D_80102B40[];
extern s16 D_80106630;

u8 *func_800EF760_ovl1(void) {
    if (D_80106630 < 0) {
        return D_80102B40;
    }
    return func_8010CC38_ovl2();
}
