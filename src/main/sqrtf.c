/* Originally func_80034B40 (its address name in decompdecomp's split assembly); the name sqrtf comes from decompdecomp's symbol list. */
/* libultra's sqrtf (gu/sqrtf.s): one sqrt.s. common.h is left out: it declares sqrtf static, which would make this symbol local. */
typedef float f32;

f32 sqrtf(f32 x) {
    return __builtin_sqrtf(x);
}
