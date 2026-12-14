#include "common.h"

typedef struct { f32 x, y, z; } V3;
#ifdef TARGET_PC
/* PC: the calls below take the address of +0x120 of this record. The member that the address is counted from must reach
 * that far, or Clang's UndefinedBehaviorSanitizer stops there. The record is the man's, 0x358 bytes. */
typedef union { char p0[0x358]; struct { char pad0[0x10C]; s32 f10C; }; } T;
#else
typedef struct { char p0[0x10C]; s32 f10C; } T;
#endif
typedef struct { char p0[0x2C]; SLOT_OF(T) f2C; SLOT_OF(T) f30; } O;
extern void func_8012E374(void *, V3 *, s32, void *);

void func_8011B524(O *arg0) {
    V3 v;
    v.x = 1.43f;
    v.y = 0;
    v.z = 27.77f;
    func_8012E374(SLOT_PTR(T, arg0->f30)->p0 + 0x120, &v, SLOT_PTR(T, arg0->f30)->f10C, SLOT_PTR(T, arg0->f30)->p0 + 0xFC);
    v.x = 0;
    v.y = 0;
    v.z = 73.5f;
    func_8012E374(SLOT_PTR(T, arg0->f30)->p0 + 0xFC, &v, SLOT_PTR(T, arg0->f30)->f10C, SLOT_PTR(T, arg0->f2C)->p0 + 0xFC);
}
