#include "common.h"

void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
void func_800E1A54_ovl1(s32);
void func_800E2070_ovl1(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_800E215C_ovl1(f32, f32, f32, s32);
void func_800E5F64_ovl1(s32, f32 *);
extern s32 D_80106138;
extern f32 D_80133BA8;
extern f32 D_80133BAC;
extern f32 D_80133BB0;
extern s32 D_80133BB8;

/* func_801089E8_ovl2 - name: aimCamera(target)
 *
 * Points overlay 1's camera (func_800E215C_ovl1) at a place: with target 0xFF, 500 units in front of the camera's own
 * look (func_800E2070_ovl1); otherwise at a wrestler's place (func_800E5F64_ovl1, target & 3), or halfway between two
 * (target bits 4 and 5), never below 0. While D_80133BB8 counts down it eases from the last place (1/64 a step).
 *
 * Worth knowing:
 *   - This file declares func_800E215C_ovl1 with three floats, but its C takes the third as an s32: the float's bits
 *     arrive in a2 and it stores them unchanged in D_801044BC, so the value survives.
 */
void func_801089E8_ovl2(s32 arg0) {
    f32 a[3];
    f32 b[3];
    f32 m[4][4];
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;

    if (arg0 == 0xFF) {
        func_800E1A54_ovl1(1);
        func_800E2070_ovl1(&x, &y, &z, &x2, &y2, &z2);
        func_80035D50(m, x, y, z, 1.0f, x2, y2, z2);
        func_80038B20(m, 0.0f, 0.0f, 500.0f, &x, &y, &z);
        D_80133BB8 = 0;
    } else {
        func_800E5F64_ovl1(arg0 & 3, a);
        if (arg0 & 0x30) {
            func_800E5F64_ovl1(((u32)arg0 >> 4) & 3, b);
            x = -(a[0] + b[0]) * 0.5f;
            z = (a[2] + b[2]) * 0.5f;
            y = (a[1] + b[1]) * 0.5f;
        } else {
            x = -a[0];
            z = a[2];
            y = a[1];
        }
    }
    if (y < 0.0f) {
        y = 0.0f;
    }
    if (D_80133BB8 == 0) {
        D_80133BA8 = x;
        D_80133BAC = y;
        D_80133BB0 = z;
    } else {
        x2 = x + (D_80133BA8 - x) * D_80133BB8 * 0.015625f;
        y2 = y + (D_80133BAC - y) * D_80133BB8 * 0.015625f;
        z2 = z + (D_80133BB0 - z) * D_80133BB8 * 0.015625f;
        x = x2;
        y = y2;
        z = z2;
        if (arg0 & 0x80) {
            D_80133BB8 -= 8;
        } else {
            D_80133BB8--;
        }
        if (D_80133BB8 < 0) {
            D_80133BB8 = 0;
        }
    }
    func_800E215C_ovl1(x, y, z, arg0 & 1);
    if (D_80106138 < 0x100) {
        D_80106138++;
    }
}
