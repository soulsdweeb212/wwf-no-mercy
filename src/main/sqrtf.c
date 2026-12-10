/* Originally func_80034B40 (its address name in decompdecomp's split assembly); the name sqrtf comes from decompdecomp's symbol list. */
/* libultra's sqrtf (gu/sqrtf.s): one sqrt.s. common.h is left out: it declares sqrtf static, which would make this symbol local. */
typedef float f32;

#ifdef TARGET_PC
/* PC: every other game file gets port.h's rename of sqrtf to n64_sqrtf through common.h, which this file leaves
 * out. So it renames its definition here: under the name sqrtf it would stand in for the C library's sqrtf in the
 * whole program, LibUltraShip's renderer included. */
#define sqrtf n64_sqrtf
#endif
f32 sqrtf(f32 x) {
    return __builtin_sqrtf(x);
}
