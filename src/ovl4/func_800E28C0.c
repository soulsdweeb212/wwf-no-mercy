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
f32 sqrtf(f32);

extern s32 D_80097EC0;
extern s16 D_800A8968;
extern s32 D_800A9950;
extern View D_80158EC0[];
extern f32 D_80159020;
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

void func_800E28C0(void) {
    u16 mask;
    u16 n;
    u32 i;
    s32 first;
    f32 x, z;
    f32 minX, minZ, maxX, maxZ;
    f32 sumY;
    f32 cx, cz;
    f32 zoom;
    f32 limit;
    f32 camY, camZ;

    n = 0;
    maxZ = maxX = minX = minZ = 0.0f;
    if (D_80097EC0 & 0x1C82000) {
        mask = func_800EE594();
    } else {
        mask = func_80116130();
    }
    if ((D_80097EC0 & 0x4000) || (D_800A9950 & 0x100000)) {
        mask = func_80116130() ^ 0x3C0;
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
    cx = (maxX + minX) * 0.5;
    cz = -(maxZ + minZ) * 0.5;
    if (n != 0) {
        sumY /= n;
    }
    x = func_8000567C(maxX - minX) * 1.4;
    z = func_8000567C(maxZ - minZ);
    if (z < x) {
        zoom = x;
    } else {
        zoom = z;
    }
    if (D_800A8968 == 20) {
        zoom = x;
    }
    zoom *= 0.01;
    if (D_800A8968 >= 10) {
        limit = 30.0f;
    } else {
        limit = 9.0f;
    }
    if (zoom >= limit && cz >= -280.0) {
        sumY = 150.0f;
        cx = 0.0f;
        zoom = 14.0f;
        cz = cx;
    }
    D_80159020 = D_80159020 - (D_80159020 - zoom) * 0.1;
    camZ = cz + 400.0f + D_80159020 * 100.0f;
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
    case 23:
        camY = D_80159020 * 30.0f + 120.0f;
        break;
    case 21:
        if (cx < -340.0f) {
            cx = -340.0f;
        } else if (cx > 240.0f) {
            cx = 240.0f;
        }
        camY = D_80159020 * 30.0f + 120.0f;
        break;
    case 24:
        if (cx < -300.0f) {
            cx = -300.0f;
        } else if (cx > 300.0f) {
            cx = 300.0f;
        }
        camY = D_80159020 * 30.0f + 120.0f;
        break;
    case 22:
        if (cx < -500.0f) {
            cx = -500.0f;
        } else if (cx > 420.0f) {
            cx = 420.0f;
        }
        if (camZ < 200.0f) {
            camZ = 220.0f;
        }
        camY = D_80159020 * 30.0f + 120.0f;
        break;
    case 20:
        camY = D_80159020 * 30.0f + 150.0f;
        break;
    default:
        camY = D_80159020 * 40.0f + 300.0f;
        break;
    }
    x = D_80159024 - cx;
    z = D_8015902C - camZ;
    if (sqrtf(x * x + z * z) >= 80.0f) {
        D_8015903C = cx;
        D_80159040 = camY;
        D_80159044 = camZ;
        D_80159048 = cx;
        D_80159050 = cz;
    }
    x = D_80159030 - cx;
    z = D_80159038 - cz;
    if (sqrtf(x * x + z * z) >= 40.0f) {
        D_8015903C = cx;
        D_80159040 = camY;
        D_80159044 = camZ;
        D_80159048 = cx;
        D_80159050 = cz;
    }
    if (D_800A8968 >= 10) {
        if (D_800A8968 == 20) {
            sumY -= D_80159020 * 20.0f;
            D_80159044 += D_80159020 * 50.0f + 350.0f;
        } else {
            sumY -= D_80159020 * 5.0f;
        }
    } else {
        sumY -= D_80159020 * 10.0f;
    }
    if (func_8000567C(D_80159034 - sumY) >= 40.0f) {
        D_8015904C = sumY;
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
