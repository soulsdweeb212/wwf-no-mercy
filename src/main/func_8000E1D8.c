#include "common.h"

#ifdef TARGET_PC
/* PC: the two matrices hold floats; port_decls.h declares the functions with that type. */
typedef f32 Mtx[4][4];
#else
typedef struct {
    s32 m[4][4];
} Mtx;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001580 and func_800015A4 */
void func_80001580(void *, Mtx *, Mtx *);
void func_800015A4(void *, u16);
#endif
void func_800015AC(void *, u8, u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(Mtx *, Mtx *, f32 (*)[4]);
#endif
f32 func_800055D8(f32, f32);
f32 func_80034EF0(f32);
f32 func_80036460(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80035040 */
void func_80035040(Mtx *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
void func_800359D0(Mtx *, u16 *, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
extern u16 D_80047EBC;
extern Mtx D_80069850;
extern Mtx D_80069890;
extern f32 D_800698D0;
extern f32 D_800698D4;
extern f32 D_800698D8;
extern f32 D_800698DC;
extern f32 D_800698E0;
extern f32 D_800698E4;

void func_8000E1D8(void *gfx, f32 pitch, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ, u16 flag) {
    f32 mf[4][4];
    u16 perspNorm;
    f32 ox, oy, ow;
    f32 yaw;
    f32 s;
    f32 upX, upZ;
    f32 px, pz;
    s32 y;

    yaw = func_800055D8(eyeX - atX, atZ - eyeZ);
    if (flag) {
        px = func_80036460(-yaw) * -1280.0;
        pz = func_80034EF0(-yaw) * -1280.0;
    }
    s = func_80036460(pitch);
    upX = s * func_80034EF0(yaw);
    upZ = s * func_80036460(yaw);
    s = func_80034EF0(pitch);
    D_800698D8 = eyeZ;
    D_800698DC = atX;
    D_800698D0 = eyeX;
    D_800698D4 = eyeY;
    D_800698E0 = atY;
    D_800698E4 = atZ;
    func_800359D0(&D_80069850, &perspNorm, 33.0f, 1.3333334f, 16.0f, 8192.0f, 1.0f);
#ifdef TARGET_PC
    func_80035040(D_80069890, eyeX, eyeY, eyeZ, atX, atY, atZ, upX, s, upZ);
#else
    func_80035040(&D_80069890, eyeX, eyeY, eyeZ, atX, atY, atZ, upX, s, upZ);
#endif
    func_80001580(gfx, &D_80069850, &D_80069890);
    func_800015A4(gfx, perspNorm);
    if (flag) {
#ifdef TARGET_PC
        func_80001E08(D_80069890, D_80069850, mf);
#else
        func_80001E08(&D_80069890, &D_80069850, mf);
#endif
        func_80038B20(mf, px, 0.0f, pz, &ox, &oy, &ow);
        if (ow >= -1.0) {
            ow = -1.0f;
        }
        y = oy * 120.0 / ow;
        if (y < 0) {
            y = 0;
        } else if (y > 240) {
            y = 240;
        }
        func_800015AC(gfx, flag, y);
    }
    D_80047EBC++;
}
