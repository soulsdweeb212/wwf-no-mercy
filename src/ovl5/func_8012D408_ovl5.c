#include "common.h"

typedef struct {
    u8 pad0[0x300];
    s16 unk300;
    u8 pad302[0x16];
} Man; /* 0x318 bytes */

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x65A];  /* N64 +0x000 */
    /* N64 +0x423: the N64 view's byte there is the low byte of the s16 at +0x422, which func_801244B0_ovl5 writes
     * (sh) and this file reads at +0x423 (lbu) to pass it on as a u8. The PC view takes the whole s16 at +0x422: the
     * u8 parameters it goes to take its low byte from the number, as the N64 reads it. */
    s16 unk423;
    u8 pad424[0x9C]; /* N64 +0x424 */
    Man *unk4BC;     /* N64 +0x4BC */
} Scene;
_Static_assert(offsetof(Scene, unk423) == OVL5_SCENE_PC_OFFSET(0x422) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x423];
    u8 unk423;
    u8 pad424[0x98];
    Man *unk4BC;
} Scene;
#endif

void func_8012AD00_ovl5(Scene *, s32, s16, s32, f32, f32, f32, s16, s16);
s16 func_8012E550_ovl5(u8);
s16 func_8012E5AC_ovl5(u8);
void func_80146B30_ovl5(s32);
extern s32 D_801506B4;

/* Places the men of the preview for a row of a move page (page -1 and the default: nobody). */
void func_8012D408_ovl5(s32 page, s32 row, s32 item, Scene *arg3) {
    arg3->unk4BC[0].unk300 = 0;
    arg3->unk4BC[1].unk300 = 0;
    arg3->unk4BC[2].unk300 = 0;
    switch (page) {
    case -1:
        func_8012AD00_ovl5(arg3, 0, 0x1C, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        D_801506B4 = 0;
        break;
    case 0:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
        case 1:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -36.75f, 90.0f, 0.0f, 0x400, 0x2E81);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 36.75f, 90.0f, 0.0f, -0x400, 0x2E82);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        case 2:
        case 3:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -26.75f, 90.0f, 0.0f, 0x400, 0x2E85);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 26.75f, 90.0f, 0.0f, 0x400, 0x2E86);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        case 4:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 26.75f, 90.0f, 0.0f, 0x400, 0x2E86);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, -26.75f, 90.0f, 0.0f, 0x400, 0x2E85);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        }
        break;
    case 1:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
        case 1:
        case 4:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 0.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        case 2:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 0.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        case 3:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -50.25f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 50.25f, 90.0f, 0.0f, -0x400, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        }
        break;
    case 2:
        func_80146B30_ovl5(0);
        func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -180.0f, 90.0f, 0.0f, 0x400, func_8012E5AC_ovl5(arg3->unk423));
        func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        D_801506B4 = 1;
        break;
    case 3:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
            if (item == 5) {
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -65.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
                func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 65.0f, 90.0f, 0.0f, -0x400, 0x324E);
                func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                D_801506B4 = 2;
            } else {
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -65.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
                func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 65.0f, 90.0f, 0.0f, 0x400, 0x324D);
                func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                D_801506B4 = 2;
            }
            break;
        case 1:
            if (item == 3) {
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -75.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
                func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 75.0f, 90.0f, 0.0f, 0x400, 0x324E);
                func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                D_801506B4 = 2;
            } else {
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -75.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
                func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 75.0f, 90.0f, 0.0f, -0x400, 0x324D);
                func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                D_801506B4 = 2;
            }
            break;
        case 2:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 0.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        }
        break;
    case 4:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
        case 1:
        case 2:
        case 8:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 140.0f, 90.0f, 140.0f, 0x200, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        case 7:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 178.0f, 90.0f, 178.0f, 0x200, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        case 3:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 153.5f, 90.0f, 157.2f, 0x200, 0x2E89);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 203.8f, 90.0f, 206.7f, -0x600, 0x2E8A);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        case 4:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 178.0f, 90.0f, 178.5f, 0x200, 0x2E8D);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 199.4f, 90.0f, 199.7f, 0x200, 0x2E8E);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        case 5:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 165.0f, 90.0f, 165.0f, 0x200, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 230.0f, 90.0f, 230.0f, -0x600, 0x2F3C);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        case 6:
            switch (item) {
            case 1:
            case 4:
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 230.0f, 90.0f, -230.0f, -0x600, 0x2F3C);
                break;
            default:
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 230.0f, 90.0f, 230.0f, -0x600, 0x2F3C);
                break;
            }
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        }
        break;
    case 5:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 190.7f, 90.0f, 0.0f, 0x400, 0x2E91);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 265.0f, 90.0f, 0.0f, -0x400, 0x2E92);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 200.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        }
        break;
    case 6:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
        case 2:
        case 3:
        case 4:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        case 1:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 265.0f, 90.0f, 0.0f, -0x400, 0x2E95);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 190.7f, 90.0f, 0.0f, 0x400, 0x2E96);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        }
        break;
    case 7:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 0.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        case 1:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -35.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 35.0f, 90.0f, 0.0f, -0x400, func_8012E5AC_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        }
        break;
    case 8:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
        case 1:
        case 3:
        case 4:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 0.0f, 90.0f, 0.0f, 0x800, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        case 2:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 0.0f, 90.0f, 0.0f, 0x800, 0x2F8B);
            func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 1;
            break;
        }
        break;
    case 9:
        func_80146B30_ovl5(0);
        switch (row) {
        case 0:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, -50.0f, 90.0f, 60.0f, 0x555, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, -50.0f, 90.0f, -60.0f, 0x2AA, func_8012E550_ovl5(arg3->unk423));
            func_8012AD00_ovl5(arg3, 2, 0x1C, 4, 50.0f, 90.0f, 0.0f, -0x400, 0x310C);
            D_801506B4 = 3;
            break;
        case 1:
            switch (item) {
            case 0:
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 230.0f, 90.0f, 230.0f, -0x600, 0x2F3C);
                func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                D_801506B4 = 1;
                break;
            case 1:
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 230.0f, 90.0f, -230.0f, -0x600, 0x2F3C);
                func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                D_801506B4 = 1;
                break;
            case 2:
                func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
                func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
                D_801506B4 = 1;
                break;
            }
            break;
        case 2:
            func_8012AD00_ovl5(arg3, 0, 0x1C, 4, 0.0f, 90.0f, 0.0f, 0x800, 0x316E);
            func_8012AD00_ovl5(arg3, 1, 0x1C, 4, 0.0f, 90.0f, -5.0f, 0x800, 0x316D);
            func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
            D_801506B4 = 2;
            break;
        }
        break;
    default:
        func_8012AD00_ovl5(arg3, 0, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        func_8012AD00_ovl5(arg3, 1, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        func_8012AD00_ovl5(arg3, 2, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089);
        D_801506B4 = 0;
        break;
    }
}
