/* func_800055D8: the angle of the vector (x, y), measured from the y axis towards the x axis, in radians from -pi to
 * pi. Suggested name: atan2f(x, y).
 *
 *     x == 0:  y >= 0 ? 0 : pi
 *     x >  0:  pi / 2 - atan(y / x)
 *     x <  0:  -(atan(y / x) + pi / 2)
 *
 * That is C's atan2(x, y), with the first argument on the sine side. func_800054E0 is the arc tangent (a continued
 * fraction of 8 terms; 1 / x when |x| > 1). The comparisons are done in double. The file also declares functions and
 * data it does not use. 7 functions call it: func_8000E1D8 (the camera's yaw, from eye - at), func_80015540 and
 * func_8001ED20 in main, 3 in overlay 4 and func_8013C4B4_ovl5. */
#include "common.h"

void func_800067CC(s32, s32);
void func_80006B40(s32, s32);
f32 func_800054E0(f32);
extern u8 D_80043650[];
extern u8 D_8006330C[];
extern u16 D_8006331C;

void func_80005EC0(s32 a, s32 b, s32 c, s32 d);

f32 func_800055D8(f32 x, f32 y) {
    if (x == 0.0) {
        if (y >= 0.0) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    if (x >= 0.0) {
        return 1.5707963267948966 - func_800054E0(y / x);
    }
    return -(func_800054E0(y / x) + 1.5707963267948966);
}


