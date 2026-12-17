#include "common.h"

#ifdef TARGET_PC
/* PC: the record's first field is the address of six tracks' addresses (Key ** in func_800E1C2C_ovl1's view), s32 *
 * here; func_800E17EC_ovl1 takes a track's address. */
typedef struct {
    void **unk0;
    s32 unk4;
} Unk80104470;

s32 func_800E17EC_ovl1(void *, s32, s32, f32 *, s32);
#else
typedef struct {
    s32 *unk0;
    s32 unk4;
} Unk80104470;

s32 func_800E17EC_ovl1(s32, s32, s32, f32 *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E2120_ovl1 */
void func_800E2120_ovl1(f32, f32, f32, f32, f32, f32);
#endif
extern Unk80104470 *D_80104470;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801044A8 (a CameraPair) */
extern f32 D_801044A8[3];
#endif
extern s32 D_801044CC;
extern s32 D_801044D0;
extern s32 D_801044D4;
extern s32 D_801044D8;
extern s32 D_801044F8[];
extern s32 D_80104510[];
extern s32 D_80104528[];
extern f32 D_80104540[];
extern s32 D_801064C0;

/* func_800E1A54_ovl1 - name: cameraPathStep(hold)
 *
 * Moves the six tracks of the camera path D_80104470[D_801044D4] on by the frame's ticks (forwards or backwards) and,
 * unless hold, sets the camera's vectors from them (func_800E2120_ovl1).
 */
#ifdef TARGET_PC
/* PC: q holds the six tracks' addresses, pointers (s32 on the N64). */
void func_800E1A54_ovl1(s32 arg0) {
    void **q;
    s32 i;

    q = D_80104470[D_801044D4].unk0;
    for (i = 0; i < 6; i++) {
        if (D_80104528[i] != 0) {
            if (D_80104528[i] > 0) {
                D_801044F8[i] += D_801064C0;
                if (func_800E17EC_ovl1(q[i], D_80104510[i], D_801044F8[i], &D_80104540[i], i) == 0) {
                    D_801044F8[i] = 0;
                    D_80104528[i] = 0;
                }
            } else {
                D_801044F8[i] -= D_801064C0;
                if (D_801044F8[i] < 0) {
                    D_801044F8[i] = 0;
                    D_80104528[i] = 0;
                }
                func_800E17EC_ovl1(q[i], D_80104510[i], D_801044F8[i], &D_80104540[i], i);
            }
        }
    }
    if (arg0 == 0) {
        func_800E2120_ovl1(D_80104540[0], D_80104540[1], D_80104540[2], D_80104540[3], D_80104540[4], D_80104540[5]);
        if (D_801044D8 == 0) {
            D_801044D0 = 0;
            D_801044CC = 0;
            D_801044D8 = -1;
#ifdef TARGET_PC
            /* PC: D_801044A8 is a CameraPair (port_decls.h); the N64 file names its first vector as an array. */
            D_801044A8.a.x = D_80104540[0];
            D_801044A8.a.y = D_80104540[1];
            D_801044A8.a.z = D_80104540[2];
#else
            D_801044A8[0] = D_80104540[0];
            D_801044A8[1] = D_80104540[1];
            D_801044A8[2] = D_80104540[2];
#endif
        }
    }
}
#else
void func_800E1A54_ovl1(s32 arg0) {
    s32 *q;
    s32 i;

    q = D_80104470[D_801044D4].unk0;
    for (i = 0; i < 6; i++) {
        if (D_80104528[i] != 0) {
            if (D_80104528[i] > 0) {
                D_801044F8[i] += D_801064C0;
                if (func_800E17EC_ovl1(q[i], D_80104510[i], D_801044F8[i], &D_80104540[i], i) == 0) {
                    D_801044F8[i] = 0;
                    D_80104528[i] = 0;
                }
            } else {
                D_801044F8[i] -= D_801064C0;
                if (D_801044F8[i] < 0) {
                    D_801044F8[i] = 0;
                    D_80104528[i] = 0;
                }
                func_800E17EC_ovl1(q[i], D_80104510[i], D_801044F8[i], &D_80104540[i], i);
            }
        }
    }
    if (arg0 == 0) {
        func_800E2120_ovl1(D_80104540[0], D_80104540[1], D_80104540[2], D_80104540[3], D_80104540[4], D_80104540[5]);
        if (D_801044D8 == 0) {
            D_801044D0 = 0;
            D_801044CC = 0;
            D_801044D8 = -1;
#ifdef TARGET_PC
            /* PC: as above. */
            D_801044A8.a.x = D_80104540[0];
            D_801044A8.a.y = D_80104540[1];
            D_801044A8.a.z = D_80104540[2];
#else
            D_801044A8[0] = D_80104540[0];
            D_801044A8[1] = D_80104540[1];
            D_801044A8[2] = D_80104540[2];
#endif
        }
    }
}
#endif
