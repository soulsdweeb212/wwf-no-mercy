#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u8 pad264[0xB4];
} Man;

typedef struct {
    f32 m[4][4];
} Mtx;

typedef struct {
    s16 x, y, z, angle;
    s16 unk8[4];
} Place;

extern Man *D_80106128;
extern s32 D_80104CD0;
extern Place D_80105B18[];
extern s16 D_80105B48;
extern s16 D_80105B4A;
extern s16 D_80105B4C;
void func_80035D50(Mtx *, f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(Mtx *, f32, f32, f32, f32 *, f32 *, f32 *);
#endif

/* func_8011AD70_ovl3 - name: placeMenuWrestler(index, state)
 *
 * When state's low four bits are 0, puts menu wrestler `index` at its first place in D_80105B18 (two places of 8 bytes
 * for each wrestler: x, y, z, angle), as seen from the camera point (D_80105B48, D_80105B4A, D_80105B4C): its position
 * (+0x254) and its angle (+0x260, the place's angle less 0x200).
 *
 * Terms:
 *   menu wrestler   one of the 0x318-byte records at D_80106128 (overlay 1).
 *
 * Worth knowing:
 *   - func_8011B47C_ovl3 passes D_801066DC, func_8011B190_ovl3 passes 0.
 */
void func_8011AD70_ovl3(s32 arg0, s32 arg1) {
    Man *man = &D_80106128[arg0];
    f32 v[3];
    Mtx m;

    if (!(arg1 & 0xF)) {
        v[0] = D_80105B48;
        v[1] = D_80105B4A;
        v[2] = D_80105B4C;
        D_80104CD0 = -0x200;
        func_80035D50(&m, 0.0f, 45.0f, 0.0f, 1.0f, v[0], v[1], v[2]);
        func_80038B20(&m, D_80105B18[arg0].x, D_80105B18[arg0].y, D_80105B18[arg0].z, &v[0], &v[1], &v[2]);
        man->unk254 = v[0];
        man->unk258 = v[1];
        man->unk25C = v[2];
        man->unk260 = D_80104CD0 + D_80105B18[arg0].angle;
    }
}
