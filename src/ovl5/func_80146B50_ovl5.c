#include "common.h"

f32 func_80034EF0(f32);
f32 func_80036460(f32);
#ifdef TARGET_PC
/* PC: D_8016D900 to D_8016D914 are the eye and the target of the first of the three cameras at D_8016D900
 * (func_80146A14_ovl5's view). */
typedef struct {
    f32 eyeX, eyeY, eyeZ;
    f32 atX, atY, atZ;
} Camera;

extern Camera D_8016D900[3];
#define D_8016D904 (D_8016D900[0].eyeY)
#define D_8016D908 (D_8016D900[0].eyeZ)
#define D_8016D90C (D_8016D900[0].atX)
#define D_8016D910 (D_8016D900[0].atY)
#define D_8016D914 (D_8016D900[0].atZ)
#else
extern f32 D_8016D900;
extern f32 D_8016D904;
extern f32 D_8016D908;
extern f32 D_8016D90C;
extern f32 D_8016D910;
extern f32 D_8016D914;
#endif
extern f32 D_8016D948;
extern f32 D_8016D94C;

void func_80146B50_ovl5(f32 arg0, f32 arg1) {
    f32 radius;
    f32 height;
    f32 angle;
    f32 dist;
    f32 x;
    f32 tx;

    angle = D_8016D948 - arg0;
    D_8016D948 = angle;
    if (angle > 360.0f) {
        D_8016D948 = angle - 360.0f;
    }
    if (D_8016D948 < 0.0f) {
        D_8016D948 += 360.0f;
    }
    dist = D_8016D94C + arg1;
    D_8016D94C = dist;
    if (dist < 800.0f) {
        D_8016D94C = 800.0f;
    }
    if (D_8016D94C > 2000.0f) {
        D_8016D94C = 2000.0f;
    }
    radius = D_8016D94C * 0.17500001f;
    height = D_8016D94C * 0.26000002f;
    x = func_80036460(D_8016D948 * 0.017453294f) * radius;
    D_8016D910 = 180.0f;
    D_8016D90C = x;
    D_8016D914 = func_80034EF0(D_8016D948 * 0.017453294f) * radius;
    tx = D_8016D90C + (func_80036460((D_8016D948 + 90.0f) * 0.017453294f) * D_8016D94C);
    D_8016D904 = D_8016D910 + height;
#ifdef TARGET_PC
    /* PC: the first camera's eyeX, as above. */
    D_8016D900[0].eyeX = tx;
#else
    D_8016D900 = tx;
#endif
    D_8016D908 = D_8016D914 + (func_80034EF0((D_8016D948 + 90.0f) * 0.017453294f) * D_8016D94C);
}
