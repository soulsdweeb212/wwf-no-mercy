#include "common.h"

typedef struct S8009ED0C {
    char pad0[0x10];
    s32 unk10;
} S8009ED0C;
typedef struct S800A84F0 {
    char pad0[0x23C];
    s32 unk23C;
} S800A84F0;

extern s32 D_800457A0;
extern s32 D_80097EC0;
#ifndef TARGET_PC /* on PC, the file writes D_8009ED1C, the variable at D_8009ED0C + 0x10, by its own name */
extern S8009ED0C D_8009ED0C;
#else
extern s32 D_8009ED1C;
#endif
extern s32 D_800A10B0;
#ifndef TARGET_PC /* on PC, the file writes D_800A872C, the variable at D_800A84F0 + 0x23C, by its own name */
extern S800A84F0 D_800A84F0;
#else
extern s32 D_800A872C;
#endif
extern s32 D_801056D0;
extern s32 D_80124148;
extern s32 D_8015CD04;
extern s32 D_8015CD80;

void func_8002585C(void);
void func_800E18E4_ovl1(s16 ***);
void func_800E2E88_ovl1(void);
void func_801067B4_ovl2(void);
s32 func_8010CD18_ovl2(void);
void func_801178A0_ovl2(void);
void func_8011D640_ovl2(void);

/* func_80106804_ovl2 - name: startOpening()
 *
 * Sets overlay 2 up when overlay 1 starts it (overlay 2's entry func_80106760_ovl2 only calls it): starts the camera
 * path D_80124148 (func_800E18E4_ovl1), clears D_800457A0 (no fade asked) and D_8015CD04, sets the fade D_801056D0
 * to 0xFF, links overlay 2's scene nodes (setUpOpeningScene, func_801067B4_ovl2), loads the options from the save
 * image (loadOptions, func_800E2E88_ovl1) unless the mode D_800A10B0 is 0x18, and then: when the mode has bit 0x10
 * or 0x20, sets D_8009ED1C to 2 and, in mode 0x18 when bit 0x08000000 of D_80097EC0 is clear, picks the first screen
 * (pickWinnerScreen, func_8010CD18_ovl2, into the screen number D_800A872C); otherwise clears D_80097EC0, starts the
 * opening's scenes (func_801178A0_ovl2) and sets D_8015CD80 to 0x20. Ends with the scene graphics
 * (initSceneGraphics, func_8011D640_ovl2) and func_8002585C.
 *
 * Worth knowing:
 *   - The C writes D_8009ED1C and D_800A872C through structs laid over D_8009ED0C and D_800A84F0 (+0x10 and +0x23C);
 *     the assembly writes 0x8009ED1C and 0x800A872C, which other files name directly.
 */
void func_80106804_ovl2(void) {
    func_800E18E4_ovl1(&D_80124148);
    D_800457A0 = 0;
    D_801056D0 = 0xFF;
    D_8015CD04 = 0;
    func_801067B4_ovl2();
    if (D_800A10B0 != 0x18) {
        func_800E2E88_ovl1();
    }
    if (D_800A10B0 & 0x30) {
#ifdef TARGET_PC
        /* PC: the N64 writes the word at 0x8009ED1C (D_8009ED0C + 0x10), which overlay 1 and overlay 2's other
         * files name D_8009ED1C; on the PC that is a variable of its own, so this file writes it by that name. */
        D_8009ED1C = 2;
#else
        D_8009ED0C.unk10 = 2;
#endif
        if (D_800A10B0 == 0x18 && !(D_80097EC0 & 0x08000000)) {
#ifdef TARGET_PC
            /* PC: the N64 writes the word at 0x800A872C (D_800A84F0 + 0x23C), the screen number that overlay 1 and
             * overlay 2's other files name D_800A872C: a variable of its own on the PC. */
            D_800A872C = func_8010CD18_ovl2();
#else
            D_800A84F0.unk23C = func_8010CD18_ovl2();
#endif
        }
    } else {
        D_80097EC0 = 0;
        func_801178A0_ovl2();
        D_8015CD80 = 0x20;
    }
    func_8011D640_ovl2();
    func_8002585C();
}
