#include "common.h"

#ifdef TARGET_PC
/* PC: this file's vectors are port_decls.h's camera vectors. */
typedef CameraVector Vec3f;
typedef CameraPair Pair;
#else
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f a;
    Vec3f b;
} Pair;
#endif

typedef struct {
    f32 m[4][4];
} Mtx;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000E4BC and func_8000E538 */
void func_8000E4BC(s32, f32, f32, f32, f32, f32, f32, f32);
void func_8000E538(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
void func_80035D50(Mtx *, f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(Mtx *, f32, f32, f32, f32 *, f32 *, f32 *);
#endif
void func_800E2188_ovl1(Vec3f *, Vec3f *, Vec3f *, s32);
extern s32 D_800F5590;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80104478, D_80104490, D_801044A8 and D_801044C0 */
extern Pair D_80104478;
extern Pair D_80104490;
extern Pair D_801044A8;
extern Vec3f D_801044C0;
#endif
extern s32 D_80106138;

/* func_800E2388_ovl1 - name: cameraApply(frame)
 *
 * Builds the camera of a frame record from the two vectors D_80104478 (eye, inferred) and D_80104490, easing towards
 * D_801044A8 while D_80106138 counts: a look-at (func_8000E4BC) for type 0x21 of D_800F5590, otherwise a perspective
 * of D_800F5590 degrees and a look-at (func_8000E538).
 */
#ifdef TARGET_PC
/* PC: arg0 is the address of a frame record (port.h's FrameRecord, an entry of D_801059E0), an s32 on the N64. */
void func_800E2388_ovl1(FrameRecord *arg0) {
    Mtx m;
    f32 px;
    f32 py;
    f32 pz;
    f32 qx;
    f32 qy;
    f32 qz;
    f32 t;
    f32 x;
    f32 y;
    f32 z;

    func_80035D50(&m, D_80104478.b.x, D_80104478.b.y, D_80104478.b.z, 1.0f, D_80104478.a.x, D_80104478.a.y, D_80104478.a.z);
    func_80038B20(&m, 0.0f, 0.0f, 0.0f, &D_80104490.a.x, &D_80104490.a.y, &D_80104490.a.z);
    if (D_80106138 != 0) {
        func_80038B20(&m, 0.0f, 0.0f, 500.0f, &px, &py, &pz);
        func_800E2188_ovl1(&D_801044A8.a, &D_801044A8.b, &D_80104478.a, 10);
        func_80035D50(&m, D_801044A8.a.x, D_801044A8.a.y, D_801044A8.a.z, 1.0f, D_80104490.a.x, D_80104490.a.y, D_80104490.a.z);
        func_80038B20(&m, 0.0f, 0.0f, 500.0f, &qx, &qy, &qz);
        t = D_80106138;
        x = D_80104478.b.x + (D_801044A8.a.x - D_80104478.b.x) * t * 0.00390625f;
        y = D_80104478.b.y + (D_801044A8.a.y - D_80104478.b.y) * t * 0.00390625f;
        z = D_80104478.b.z + (D_801044A8.a.z - D_80104478.b.z) * t * 0.00390625f;
        D_80104478.b.x = D_801044A8.a.x;
        D_80104478.b.y = D_801044A8.a.y;
        D_80104478.b.z = D_801044A8.a.z;
        D_801044C0.x = x;
        D_801044C0.y = y;
        D_801044C0.z = z;
        D_80104490.b.x = px + (qx - px) * t * 0.00390625f;
        D_80104490.b.y = py + (qy - py) * t * 0.00390625f;
        D_80104490.b.z = pz + (qz - pz) * t * 0.00390625f;
    } else {
        D_801044C0.x = D_80104478.b.x;
        D_801044C0.y = D_80104478.b.y;
        D_801044C0.z = D_80104478.b.z;
        func_80038B20(&m, 0.0f, 0.0f, 500.0f, &D_80104490.b.x, &D_80104490.b.y, &D_80104490.b.z);
    }
    if (D_800F5590 == 0x21) {
        func_8000E4BC(arg0, D_80104478.b.z * 0.01745327777777778, D_80104490.a.x, D_80104490.a.y, D_80104490.a.z, D_80104490.b.x, D_80104490.b.y, D_80104490.b.z);
    } else {
        func_8000E538(arg0, D_800F5590, 1.3333334f, 100.0f, 4000.0f, 1.0f, D_80104490.a.x, D_80104490.a.y, D_80104490.a.z, D_80104490.b.x, D_80104490.b.y, D_80104490.b.z);
    }
}
#else
void func_800E2388_ovl1(s32 arg0) {
    Mtx m;
    f32 px;
    f32 py;
    f32 pz;
    f32 qx;
    f32 qy;
    f32 qz;
    f32 t;
    f32 x;
    f32 y;
    f32 z;

    func_80035D50(&m, D_80104478.b.x, D_80104478.b.y, D_80104478.b.z, 1.0f, D_80104478.a.x, D_80104478.a.y, D_80104478.a.z);
    func_80038B20(&m, 0.0f, 0.0f, 0.0f, &D_80104490.a.x, &D_80104490.a.y, &D_80104490.a.z);
    if (D_80106138 != 0) {
        func_80038B20(&m, 0.0f, 0.0f, 500.0f, &px, &py, &pz);
        func_800E2188_ovl1(&D_801044A8.a, &D_801044A8.b, &D_80104478.a, 10);
        func_80035D50(&m, D_801044A8.a.x, D_801044A8.a.y, D_801044A8.a.z, 1.0f, D_80104490.a.x, D_80104490.a.y, D_80104490.a.z);
        func_80038B20(&m, 0.0f, 0.0f, 500.0f, &qx, &qy, &qz);
        t = D_80106138;
        x = D_80104478.b.x + (D_801044A8.a.x - D_80104478.b.x) * t * 0.00390625f;
        y = D_80104478.b.y + (D_801044A8.a.y - D_80104478.b.y) * t * 0.00390625f;
        z = D_80104478.b.z + (D_801044A8.a.z - D_80104478.b.z) * t * 0.00390625f;
        D_80104478.b.x = D_801044A8.a.x;
        D_80104478.b.y = D_801044A8.a.y;
        D_80104478.b.z = D_801044A8.a.z;
        D_801044C0.x = x;
        D_801044C0.y = y;
        D_801044C0.z = z;
        D_80104490.b.x = px + (qx - px) * t * 0.00390625f;
        D_80104490.b.y = py + (qy - py) * t * 0.00390625f;
        D_80104490.b.z = pz + (qz - pz) * t * 0.00390625f;
    } else {
        D_801044C0.x = D_80104478.b.x;
        D_801044C0.y = D_80104478.b.y;
        D_801044C0.z = D_80104478.b.z;
        func_80038B20(&m, 0.0f, 0.0f, 500.0f, &D_80104490.b.x, &D_80104490.b.y, &D_80104490.b.z);
    }
    if (D_800F5590 == 0x21) {
        func_8000E4BC(arg0, D_80104478.b.z * 0.01745327777777778, D_80104490.a.x, D_80104490.a.y, D_80104490.a.z, D_80104490.b.x, D_80104490.b.y, D_80104490.b.z);
    } else {
        func_8000E538(arg0, D_800F5590, 1.3333334f, 100.0f, 4000.0f, 1.0f, D_80104490.a.x, D_80104490.a.y, D_80104490.a.z, D_80104490.b.x, D_80104490.b.y, D_80104490.b.z);
    }
}
#endif
