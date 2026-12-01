#include "common.h"

typedef struct {
    f32 x, y, z;
    f32 rot;
    s32 unk10;
} View;

typedef struct {
    f32 eyeX, eyeY, eyeZ;
    f32 atX, atY, atZ;
} Camera;

u16 func_800EE594(void);
u16 func_80116130(void);
f32 func_8000567C(f32);
void func_800E27C0(f32 *, f32 *);
void func_800E2284(Camera *);

extern s32 D_80097EC0;
extern s16 D_800A8968;
extern s32 D_800A9950;
extern View D_80158EC0[];
extern f32 D_80159024;
extern f32 D_80159028;
extern f32 D_8015902C;
extern f32 D_80159030;
extern f32 D_80159034;
extern f32 D_80159038;
extern f32 D_8015903C;
extern f32 D_80159040;
extern f32 D_80159044;
extern f32 D_80159048;
extern f32 D_8015904C;
extern f32 D_80159050;
extern Camera D_80159058;
extern s16 D_8016B920[];

void func_800E30D8(void) {
    u16 mask;
    u16 n;
    u16 i;
    s32 first;
    f32 x, z;
    f32 minX, minZ, maxX, maxZ;
    f32 sumY;
    f32 cx, cz;
    f32 d;
    f32 camY, camZ;

    n = 0;
    maxZ = maxX = minX = minZ = 0.0f;
    if (D_80097EC0 & 0x1C82000) {
        mask = func_800EE594();
    } else {
        mask = func_80116130();
    }
    if ((D_80097EC0 & 0x4000) || (D_800A9950 & 0x100000)) {
        mask ^= 0x3C0;
        mask >>= 6;
    }
    if (!(mask & 0xF)) {
        mask |= 0xF;
    }
    sumY = 0.0f;
    first = 1;
    for (i = 0; i < 4; i++) {
        if (D_8016B920[i] >= 0 && ((mask >> i) & 1)) {
            x = D_80158EC0[i].x;
            z = D_80158EC0[i].z;
            if (first == 1) {
                first = 0;
                minX = x;
                minZ = z;
                maxX = minX;
                maxZ = minZ;
            } else {
                if (x < minX) {
                    minX = x;
                }
                if (z < minZ) {
                    minZ = z;
                }
                if (maxX < x) {
                    maxX = x;
                }
                if (maxZ < z) {
                    maxZ = z;
                }
            }
            n++;
            sumY += D_80158EC0[i].y;
        }
    }
    cx = (maxX + minX) * 0.5f;
    cz = -(maxZ + minZ) * 0.5f;
    if (n != 0) {
        sumY /= n;
    }
    x = func_8000567C(maxX - minX);
    z = func_8000567C(maxZ - minZ);
    if (z < x) {
        d = x;
    } else {
        d = z;
    }
    switch (D_800A8968) {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        if (x < z) {
            camY = sumY + 100.0f + d * 0.5;
            camZ = 400.0f - minZ + z * 0.5f;
        } else {
            camY = sumY + 100.0f + d * 0.8;
            camZ = 400.0f - minZ + x * 1.2;
        }
        break;
    case 20:
        camY = sumY + 200.0f - z * 0.0125f;
        sumY += z * 0.0025f;
        camZ = z * 0.05f + 400.0f - minZ;
        if (func_8000567C(cx) > 90.0f) {
            if (cx < 0.0f) {
                cx = -90.0f;
            } else {
                cx = 90.0f;
            }
        }
        break;
    case 21:
        camY = sumY + 50.0f + z;
        sumY += 50.0f;
        camZ = 400.0f - minZ + x * 1.2;
        if (cx < -340.0f) {
            cx = -340.0f;
        } else if (cx > 240.0f) {
            cx = 240.0f;
        }
        break;
    case 22:
        camZ = 500.0f - minZ + d * 0.05f + (minZ + 400.0f) * 0.5f;
        camY = sumY + 50.0f + d * 1.4;
        cz -= (900.0f - z) * 0.33333334f;
        break;
    case 24:
        camY = sumY + 50.0f + z;
        sumY += 50.0f;
        camZ = 400.0f - minZ + x * 1.2;
        if (cx > 310.0f) {
            cx = 310.0f;
        } else if (cx < -310.0f) {
            cx = -310.0f;
        }
        break;
    case 23:
        camY = sumY + 50.0f + z;
        sumY += 50.0f;
        camZ = 400.0f - minZ + x * 1.25;
        if (cx > 475.0f) {
            cx = 475.0f;
        } else if (cx < -220.0f) {
            cx = -220.0f;
        }
        break;
    default:
        camY = camZ = 0.0f;
        break;
    }
    if (func_8000567C(D_80159048 - cx) > 40.0f) {
        D_80159048 = cx;
        D_8015903C = cx;
    }
    if (func_8000567C(D_8015904C - sumY) > 40.0f) {
        D_8015904C = sumY;
    }
    if (func_8000567C(D_80159050 + maxZ) > 50.0f) {
        D_80159050 = cz;
    }
    if (func_8000567C(D_80159040 - camY) > 40.0f) {
        D_80159040 = camY;
    }
    if (func_8000567C(D_80159044 - camZ) > 50.0f) {
        D_80159044 = camZ;
    }
    func_800E27C0(&D_8015903C, &D_80159024);
    func_800E27C0(&D_80159040, &D_80159028);
    func_800E27C0(&D_80159044, &D_8015902C);
    func_800E27C0(&D_80159048, &D_80159030);
    func_800E27C0(&D_8015904C, &D_80159034);
    func_800E27C0(&D_80159050, &D_80159038);
    D_80159058.eyeX = D_80159024;
    D_80159058.eyeY = D_80159028;
    D_80159058.eyeZ = D_8015902C;
    D_80159058.atX = D_80159030;
    D_80159058.atY = D_80159034;
    D_80159058.atZ = D_80159038;
    func_800E2284(&D_80159058);
}
