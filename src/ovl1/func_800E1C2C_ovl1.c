#include "common.h"

typedef struct {
    s16 v;
    s16 t;
} Key;

typedef struct {
    Key **unk0;
    u16 unk4;
    u16 unk6;
} Entry;

s32 func_800E17C0_ovl1(Key *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E2120_ovl1 */
void func_800E2120_ovl1(f32, f32, f32, f32, f32, f32);
#endif
extern s32 D_800F5594;
extern Entry *D_80104470;
extern s32 D_801044D4;
extern s32 D_80104510[];
extern s32 D_80104528[];
extern f32 D_80104540[];

/* func_800E1C2C_ovl1 - name: cameraPathStart(id)
 *
 * Finds the path with id in D_80104470's table (ended by an entry whose tracks are NULL) and puts the camera at its
 * tracks' ends. Returns -1, or 0 when there is no such path.
 */
s32 func_800E1C2C_ovl1(s32 arg0) {
    Entry *e = D_80104470;
    s32 found = -1;
    s32 i;
    Key **src;
    s32 n;

    for (i = 0; e->unk0 != NULL; e++, i++) {
        if (e->unk6 == arg0) {
            found = i;
        }
    }
    if (found < 0) {
        return 0;
    }
    if (D_800F5594 != arg0) {
        D_800F5594 = arg0;
        D_801044D4 = found;
        src = D_80104470[found].unk0;
        for (i = 0; i < 6; i++) {
            n = func_800E17C0_ovl1(src[i]);
            D_80104510[i] = n;
            D_80104540[i] = src[i][n - 1].v;
            D_80104528[i] = 0;
        }
        func_800E2120_ovl1(D_80104540[0], D_80104540[1], D_80104540[2], D_80104540[3], D_80104540[4], D_80104540[5]);
    }
    return -1;
}
