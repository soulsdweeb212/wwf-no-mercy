#include "common.h"

/* func_8012ECD4 and func_8012ED0C are one file: compiled apart, the assembler cannot see the instruction before
 * func_8012ED0C and pads its first mul.s with a nop that the ROM does not have. A source that holds several
 * consecutive functions is placed once, at the address of the first (build.json names the same "c" for each). */
f32 sqrtf(f32);

/* Length of a 3-vector: sqrtf(x*x + y*y + z*z); the result is not used here. */
void func_8012ECD4(f32 *v) {
    sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/* sqrtf(x*x + y*y); the result is not used here. */
void func_8012ED0C(f32 x, f32 y) {
    sqrtf(x * x + y * y);
}
