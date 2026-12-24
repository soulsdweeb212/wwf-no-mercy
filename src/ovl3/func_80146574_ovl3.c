#include "common.h"

typedef struct {
    u8 pad0[0xDC];
} Obj;

typedef struct {
    u8 pad0[0x34];
} Model;

#ifndef TARGET_PC /* on PC, port_decls.h declares these six variables and two functions */
extern s32 *D_8015704C;
extern Model D_80157050[0x4E];
extern s32 *D_80156D40[10];
extern Model D_80156D68[10];
extern Obj D_80158028;
extern Model D_80158108;
void func_800105B4(Model *, void *, s16);
void func_8000D3F8(Obj *, Model *);
#endif

/* func_80146574_ovl3 - name: freeMenuModels()
 *
 * Frees the display lists of the menu models (func_800105B4) and clears them, and the part of D_80158028.
 */
void func_80146574_ovl3(void) {
    u32 i;

    func_800105B4(D_80157050, D_8015704C, 0x4E);
    D_8015704C = 0;
    for (i = 0; i < 10; i++) {
        func_800105B4(&D_80156D68[i], D_80156D40[i], 1);
        D_80156D40[i] = 0;
    }
    func_8000D3F8(&D_80158028, &D_80158108);
}
