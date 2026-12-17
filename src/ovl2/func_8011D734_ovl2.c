#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 5 uses 0x80150640 for a variable of its own; overlay 2's is D_80150640_ovl2. */
#define D_80150640 D_80150640_ovl2
#endif

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
} Info;

#ifdef TARGET_PC
/* PC: the records of D_80150640 are port_decls.h's SceneModel, whose node takes more room on the PC: unk64 is its
 * node's matrix world. */
typedef SceneModel Spark;
#else
typedef struct {
    Info *unk0;
    u8 pad4[0x60];
    f32 unk64[4][4];
    u8 padA4[0x48];
    s16 unkEC;
    u8 unkEE;
    u8 padEF[5];
} Spark;
#endif

f32 func_80034EF0(f32);
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
f32 func_80036460(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 and D_80150640_ovl2 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
extern Spark D_80150640[];
#endif
extern s16 D_801525B4;
extern s16 D_801525BA;

/* func_8011D734_ovl2 - name: animateSceneModels(x, y, z)
 *
 * Turns each shown scene model to the angles (x, y, z), and scales or spins it by the kind of motion in bits 0 to 5
 * of its info record's +0x02: pulse, blink, spin, swing.
 */
void func_8011D734_ovl2(f32 arg0, f32 arg1, f32 arg2) {
    f32 x;
    f32 y;
    f32 z;
    Spark *p;
    s32 i;
    s32 t;
    s32 v;
    f32 s;
    f32 ax;
    f32 ay;
    f32 az;

    for (i = 0, p = D_80150640; i < D_801525B4; i++, p++) {
        t = p->unkEC;
        if (!(p->unk0->unk2 & 0x80) && p->unkEE == 0) {
#ifdef TARGET_PC
            /* PC: the node's matrix by its SceneNode name. */
            func_80038B20(p->node.world, 0.0f, 0.0f, 0.0f, &x, &y, &z);
#else
            func_80038B20(p->unk64, 0.0f, 0.0f, 0.0f, &x, &y, &z);
#endif
            ax = arg0;
            ay = arg1;
            az = arg2;
            s = 1.0f;
            switch (p->unk0->unk2 & 0x3F) {
            case 1:
                s = func_80036460(((t * 16) & 0x3FF) * 360 * (3.14159 * (1.0 / 180) / 512)) * 0.25 * s + s;
                break;
            case 2:
                v = t + p->unk0->unk3;
                if (!(v & 0x2E)) {
                    s *= 1.5;
                } else {
                    s *= 0.5;
                }
                break;
            case 3:
                v = t + p->unk0->unk3;
                if (!(v & 0x3E)) {
                    s *= 1.5;
                } else {
                    s *= 0.5;
                }
                break;
            case 4:
                v = t + p->unk0->unk3;
                if (!(v & 0x3E)) {
                    s *= 1.5;
                } else {
                    s *= 0.5;
                }
                break;
            case 5:
                v = (t & 0x7F) * 1440 * (1.0 / 512);
                if (p->unk0->unk3 != 0) {
                    v = -v;
                }
                az += v;
                s *= func_80034EF0(v * (3.14159 * (1.0 / 180))) * -0.25 + 0.75;
                break;
            case 6:
                v = func_80036460(((t * 2) & 0x3FF) * 360 * (3.14159 * (1.0 / 180) / 512)) * 180.0f;
                if (p->unk0->unk3 != 0) {
                    v = -v;
                }
                az += v;
                s *= func_80034EF0(v * (3.14159 * (1.0 / 180))) * -0.25 + 0.75;
                break;
            case 7:
                v = (t + p->unk0->unk3) % D_801525BA;
                if (v >= 3) {
                    s *= 0.5;
                }
                break;
            case 9:
                s *= 0.5;
                break;
            case 8:
                break;
            }
#ifdef TARGET_PC
            /* PC: the node's matrix by its name, as above. */
            func_80035D50(p->node.world, ax, ay, az, s, x, y, z);
#else
            func_80035D50(p->unk64, ax, ay, az, s, x, y, z);
#endif
        }
    }
}
