/* func_80010FC4: sets the position of a float matrix and leaves the rest of it alone. Suggested name:
 * setMatrixPosition(mf, x, y, z).
 *
 *     mf[3][0] = x;    (+0x30)
 *     mf[3][1] = y;    (+0x34)
 *     mf[3][2] = z;    (+0x38)
 *
 * The argument is a 4x4 float matrix as the gu library uses it (float mf[4][4], 0x40 bytes). Such a matrix acts on
 * row vectors, so its fourth row is the translation: where the object stands. The struct below is named Mtx and has
 * s32 fields only because that is what the three instructions show (sw a1, 0x30(a0); sw a2, 0x34(a0);
 * sw a3, 0x38(a0)): the function copies three 32-bit words and never uses the FPU.
 * It differs from func_80038AC0 (libultra's guTranslateF), which writes the whole matrix: the identity with x, y, z in
 * the fourth row. This one keeps the rotation and scale that are already in the matrix, so its callers use it to move
 * something whose matrix is already set up: func_80012130, for example, passes pos.x, pos.y and pos.z of
 * D_800A1130[man][0].
 * Callers declare x, y and z as f32. Under the o32 ABI a float that follows a pointer argument travels in an integer
 * register (a1, a2, a3) as its raw bits, so the s32 parameters here receive the floats' bits unchanged and the stored
 * words are the floats. */
#include "common.h"

typedef struct Mtx {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Mtx;

#ifdef TARGET_PC
/* PC: the parameters are the floats whose bits the N64 version's s32 parameters receive. */
void func_80010FC4(void *obj, f32 arg1, f32 arg2, f32 arg3) {
    f32 (*mf)[4] = obj;

    mf[3][0] = arg1;
    mf[3][1] = arg2;
    mf[3][2] = arg3;
}
#else
void func_80010FC4(Mtx *obj, s32 arg1, s32 arg2, s32 arg3) {
    obj->unk30 = arg1;
    obj->unk34 = arg2;
    obj->unk38 = arg3;
}
#endif
