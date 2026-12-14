#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose fields have other names than here. */
typedef SceneNode Model;
#define flags unk18
#define mtx local
#else
typedef struct {
    s32 unk0;
    char pad4[0x20];
    f32 unk24;
} Node;

typedef struct Model {
    s32 unk0;
    s32 unk4;
    struct Model *next;
    s32 vtx;
    s32 dl;
    Node *node;
    u8 flags;
    char pad19[3];
    f32 mtx[4][4]; /* 0x1C */
    char pad5C[0x80];
} Model;
#endif

void func_80002268(Model *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D3F0 */
void func_8000D3F0(Model *, s32);
#endif
void func_80010E50(f32 (*)[4], f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(f32 (*)[4], f32, f32, f32);
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares these */
extern Model D_8007D7B0, D_8007E868, D_8007EC60[], D_80082D40[], D_800836D8, D_80083B78;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800837B8 and D_80083C58 */
extern s32 D_800837B8[], D_80083C58[];
#endif
extern Vec3 D_80051C7C[], D_800525D0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80052354 */
extern s32 D_80052354[], D_80052684[];
#else
extern s32 D_80052684[];
#endif
extern u16 D_800525B0[], D_80052738[], D_800527CC[];
extern u8 D_80052828[];
extern u32 D_80083FD8;
extern u16 D_80083FDC;
extern s16 D_80083FDE;
extern u16 D_80083FE0;
extern s16 D_80083FE2;
extern Vec3 D_80083FE8;

/* One frame of the arenas numbered by D_80083FDE (what the parts look like is inferred from the code). D_80083FD8 is the frame
 * counter; with D_80083FE0 set it moves only on every third call (D_80083FE2 counts the calls between). D_80083FDC is the step of
 * the animation, 0 = none. The first two blocks change the display list of D_800836D8 and D_80083B78. Arena 11: the parts of
 * D_80082D40 move down (the first four are hidden), parts 5 to 8 turn, then all nine blink and are hidden. Arena 14: six parts
 * move apart in two groups of three while turning, then blink and are hidden. */
void func_8001FFA8(void) {
    u32 i;
    Model *model;
    f32 y;

    if (D_80083FE2 == 0) {
        D_80083FD8++;
        if (D_80083FE0 != 0) {
            D_80083FE2 = 2;
        }
    } else {
        D_80083FE2--;
    }
    if (D_80052738[D_80083FDE] != 0 && D_80083FD8 % D_80052828[D_80083FDE] == 0) {
        func_8000D3F0(&D_800836D8, D_800837B8[(D_80083FD8 / D_80052828[D_80083FDE]) % D_80052738[D_80083FDE]]);
    }
    if (D_800527CC[D_80083FDE] != 0 && D_80083FD8 % D_80052828[D_80083FDE] == 0) {
        func_8000D3F0(&D_80083B78, D_80083C58[(D_80083FD8 / D_80052828[D_80083FDE]) % D_800527CC[D_80083FDE]]);
    }
    switch (D_80083FDE + 10) {
    case 21:
        model = D_80082D40;
        switch (D_80083FDC) {
        case 1:
            for (i = 0; i < 9; i++, model++) {
                y = D_80051C7C[i].y - D_80083FD8 * 15;
                if (y < 0.0) {
                    y = 0.0f;
                }
                if (i < 4) {
                    model->flags |= 0x80;
                } else {
                    func_80010FC4(model->mtx, D_80051C7C[i].x, y, D_80051C7C[i].z);
                }
            }
            if (D_80083FD8 == 3) {
                D_80083FDC = 2;
            }
            break;
        case 2:
            func_80010FC4(model[4].mtx, D_80051C7C[4].x, D_80051C7C[4].y - D_80083FD8 * 15, D_80051C7C[4].z);
            if (D_80083FD8 == 6) {
                D_80083FDC = 3;
                D_80083FD8 = 0;
            }
            break;
        case 3:
            for (i = 0; i < 9; i++, model++) {
                if (i == 5) {
                    func_80010E50(model->mtx, 0.0f, 0.0f, 360 - D_80083FD8 * 10);
                } else if (i == 6) {
                    func_80010E50(model->mtx, 360 - D_80083FD8 * 10, 0.0f, 0.0f);
                } else if (i == 7) {
                    func_80010E50(model->mtx, 0.0f, 0.0f, D_80083FD8 * 10);
                } else if (i == 8) {
                    func_80010E50(model->mtx, D_80083FD8 * 10, 0.0f, 0.0f);
                }
                func_80010FC4(model->mtx, D_80051C7C[i].x, 0.0f, D_80051C7C[i].z);
            }
            if (D_80083FD8 == 8) {
                D_80083FDC = 4;
                D_80083FD8 = 0;
            }
            break;
        case 4:
            if (D_80083FD8 > 30 && (D_80083FD8 & 1) == 0) {
                for (i = 0; i < 9; i++, model++) {
                    model->flags ^= 0x80;
                }
            }
            if (D_80083FD8 == 60) {
                D_80083FDC = 0;
                for (i = 0; i < 9; i++) {
                    D_80082D40[i].flags |= 0x80;
                }
            }
            break;
        }
        break;
    case 24:
        switch (D_80083FDC) {
        case 1:
            model = D_80082D40;
            for (i = 0; i < 6; i++, model++) {
                if (i < 3) {
                    func_80010E50(model->mtx, 0.0f, D_80052684[D_80083FDE], -(f32)(D_80083FD8 * 8));
                    func_80010FC4(model->mtx, D_80083FE8.x + D_800525D0[D_80083FDE].x + D_80083FD8 * 4,
                                  D_80083FE8.y + D_800525D0[D_80083FDE].y - D_80083FD8 * 15,
                                  D_80083FE8.z + D_800525D0[D_80083FDE].z + D_80083FD8 * 4);
                } else {
                    func_80010E50(model->mtx, 0.0f, D_80052684[D_80083FDE], D_80083FD8 * 8);
                    func_80010FC4(model->mtx, D_80083FE8.x + D_800525D0[D_80083FDE].x - D_80083FD8 * 4,
                                  D_80083FE8.y + D_800525D0[D_80083FDE].y - D_80083FD8 * 15,
                                  D_80083FE8.z + D_800525D0[D_80083FDE].z - D_80083FD8 * 4);
                }
            }
            if (D_80083FD8 == 6) {
                D_80083FD8 = 0;
                D_80083FDC = 2;
            }
            break;
        case 2:
            if (D_80083FD8 > 30) {
                model = D_80082D40;
                if ((D_80083FD8 & 1) == 0) {
                    for (i = 0; i < 6; i++, model++) {
                        model->flags ^= 0x80;
                    }
                }
            }
            if (D_80083FD8 == 60) {
                D_80083FDC = 0;
                for (i = 0; i < 6; i++) {
                    D_80082D40[i].flags |= 0x80;
                }
            }
            break;
        }
        break;
    }
    func_80002268(&D_8007D7B0);
    if (D_80052354[D_80083FDE] != 0) {
        func_80002268(&D_8007E868);
    }
    if (D_80052738[D_80083FDE] != 0) {
        func_80002268(&D_800836D8);
    }
    if (D_800527CC[D_80083FDE] != 0) {
        func_80002268(&D_80083B78);
    }
    func_80002268(D_8007EC60);
    if (D_800525B0[D_80083FDE] != 0) {
        func_80002268(D_80082D40);
    }
}
