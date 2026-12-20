#include "common.h"

void func_800DD668_ovl1(s32, s32, s32);
void func_800E1FE0_ovl1(s32, s32);
extern s32 D_8009ED18;
extern s32 D_800A4038[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106450[4] */
extern s32 D_80106450;
#endif
extern s32 D_801066DC;
extern s32 D_80133B94;
extern s32 D_80133B98;

/* func_8010A948_ovl2 - name: moveVersusCamera()
 *
 * Starts the camera moves of a versus screen (func_800E1FE0_ovl1: from one camera point to another) by its step
 * count D_801066DC, once per step (D_80133B98 remembers the step it last acted on):
 *   - steps 9, 0xC and 0xF: a move picked by the current wrestler's id D_800A4038[D_80133B94] (0x101, 0x303, 0x201,
 *     0x302, 0x401 or 1); steps 0xD and 0xE: for 0x302 only, once the frame counter D_8009ED18 is past 0x180;
 *   - the other steps: below 4 a move from point 0 to 0xF, 0x10 or 0x11 by wrestler 0's path D_80106450
 *     (D_80133B98 becomes 3); from 4 on, to 0x12 for the paths 0xA, 0xB, 0x14 and 0x16 (D_80133B98 becomes 4);
 *     steps 0xA and 0xB do nothing.
 *
 * Worth knowing:
 *   - It first calls func_800DD668_ovl1(D_801066DC, 0x20, 0x3C), which does nothing (it only returns 0).
 *   - func_800E1FE0_ovl1(from, to) stops the camera's tracks (func_800E1D7C_ovl1) and starts the path between the
 *     two camera points (func_800E1DA8_ovl1).
 */
void func_8010A948_ovl2(void) {
    s32 v;

    func_800DD668_ovl1(D_801066DC, 0x20, 0x3C);
    switch (D_801066DC) {
    case 0x9:
        if (D_80133B98 != D_801066DC) {
            v = D_800A4038[D_80133B94];
            D_80133B98 = D_801066DC;
            switch (v) {
            case 0x101:
                func_800E1FE0_ovl1(0x2D, 0x2F);
                break;
            case 0x303:
                func_800E1FE0_ovl1(0x2A, 0x29);
                break;
            case 0x201:
            case 0x302:
            case 0x401:
                func_800E1FE0_ovl1(0x2B, 0x29);
                break;
            case 0x1:
                func_800E1FE0_ovl1(0x2C, 0x30);
                break;
            }
        }
        break;
    case 0xC:
        if (D_80133B98 != D_801066DC) {
            v = D_800A4038[D_80133B94];
            D_80133B98 = D_801066DC;
            switch (v) {
            case 0x303:
                func_800E1FE0_ovl1(0x2A, 0x2E);
                break;
            case 0x201:
            case 0x401:
                func_800E1FE0_ovl1(0x2B, 0x2E);
                break;
            case 0x302:
                func_800E1FE0_ovl1(0x2A, 0x30);
                break;
            }
        }
        break;
    case 0xD:
    case 0xE:
        if (D_80133B98 != D_801066DC) {
            if (D_800A4038[D_80133B94] == 0x302 && D_8009ED18 > 0x180) {
                func_800E1FE0_ovl1(0x2A, 0x31);
                D_80133B98 = D_801066DC;
            }
        }
        break;
    case 0xF:
        if (D_80133B98 != D_801066DC) {
            v = D_800A4038[D_80133B94];
            D_80133B98 = D_801066DC;
            if (v == 1) {
                func_800E1FE0_ovl1(0x2C, 0x31);
            }
        }
        break;
    default:
        if (D_801066DC >= 4) {
            if (D_80133B98 != 4) {
                D_80133B98 = 4;
#ifdef TARGET_PC
                /* PC: D_80106450 is the first entry of the array that port_decls.h declares. */
                switch (D_80106450[0]) {
#else
                switch (D_80106450) {
#endif
                case 0xA:
                case 0xB:
                case 0x14:
                case 0x16:
                    func_800E1FE0_ovl1(0, 0x12);
                    break;
                }
            }
        } else if (D_80133B98 != 3) {
            D_80133B98 = 3;
#ifdef TARGET_PC
            /* PC: as above. */
            switch (D_80106450[0]) {
#else
            switch (D_80106450) {
#endif
            case 0xA:
            case 0x14:
                func_800E1FE0_ovl1(0, 0xF);
                break;
            case 0xB:
            case 0x16:
                func_800E1FE0_ovl1(0, 0x10);
                break;
            default:
                func_800E1FE0_ovl1(0, 0x11);
                break;
            }
        }
        break;
    case 0xA:
    case 0xB:
        break;
    }
}
