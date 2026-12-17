#include "common.h"

void func_80003C94(s32 *, u16, void *);
void func_8011BE18_ovl2(s32);
extern u8 *D_801526C0[16];
extern s16 D_80152708[16];
extern s16 D_80152728[16];

/* func_8011BE78_ovl2 - name: getSmallPicture(id)
 *
 * Gives the bytes of picture id from overlay 2's cache of 16 small pictures, loading it into the entry used longest
 * ago when it is not there (func_8011BE18_ovl2 keeps the order of use).
 */
u8 *func_8011BE78_ovl2(s32 arg0) {
    s32 sp10[4];
    u8 *p;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_80152708[i] == arg0) {
            func_8011BE18_ovl2(i);
            return D_801526C0[i];
        }
    }
    p = D_801526C0[D_80152728[15]];
    func_80003C94(sp10, arg0, p);
    D_80152708[D_80152728[15]] = arg0;
    func_8011BE18_ovl2(D_80152728[15]);
    return p;
}
