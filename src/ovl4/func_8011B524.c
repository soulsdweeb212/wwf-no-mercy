#include "common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { char p0[0x10C]; s32 f10C; } T;
typedef struct { char p0[0x2C]; T *f2C; T *f30; } O;
extern void func_8012E374(void *, V3 *, s32, void *);

void func_8011B524(O *arg0) {
    V3 v;
    v.x = 1.43f;
    v.y = 0;
    v.z = 27.77f;
    func_8012E374(arg0->f30->p0 + 0x120, &v, arg0->f30->f10C, arg0->f30->p0 + 0xFC);
    v.x = 0;
    v.y = 0;
    v.z = 73.5f;
    func_8012E374(arg0->f30->p0 + 0xFC, &v, arg0->f30->f10C, arg0->f2C->p0 + 0xFC);
}
