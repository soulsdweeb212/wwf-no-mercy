/* func_80026888: the game's main loop. Suggested name: mainLoop().
 *
 * Every pass loads overlay 1 first, then runs overlay 2 (title, entrances, results), overlay 3 (the menus), overlay 5
 * (create-a-wrestler) and overlay 4 (the match), each if D_800A10B0 allows it: bit 0x1 skips overlay 2, bit 0x8 overlay 3
 * and bit 0x2 the match; bit 0x40 asks for overlay 5. D_80097FD8 says which one runs: 3, 0, 2 and 1 in the order above.
 *
 * Overlay 4 is loaded over overlay 1, and brings its own variables; the main program's stay. Two matches in a row with the
 * same seed and the same settings play the same, but about 160 variables of the main program differ before the second
 * one's first frame, and its first frame is drawn a little differently (seen by running the ROM's code without menus in
 * between). */
#include "common.h"

typedef struct S24 {
    s32 unk0[9];
} S24;
extern S24 D_80052DA0;
extern S24 D_80052DC4;
extern S24 D_80052DE8;
extern S24 D_80052E0C;
extern S24 D_80052E30;
extern s8 D_80097FD8;
extern s32 D_800A10B0;
void func_8000071C(s32);
void func_8000073C(S24);
void func_800007AC(S24);
void func_80001340(s32);
void func_800030F4(void);
void func_80003420(void);
void func_80003AB0(void);
void func_800056C0(void);
void func_8002762C(s32, s32);

void func_80026888(void) {
    func_80001340(0x1E0);
    func_80003420();
    func_800056C0();
    func_80003AB0();
    D_800A10B0 = 0;
    D_80097FD8 = 0;
    while (1) {
        func_8000073C(D_80052DA0);
        if (!(D_800A10B0 & 1)) {
            D_80097FD8 = 3;
            func_8000073C(D_80052DC4);
            func_800007AC(D_80052DC4);
        }
        if (!(D_800A10B0 & 8)) {
            D_80097FD8 = 0;
            func_8000073C(D_80052DE8);
            func_800007AC(D_80052DE8);
        }
        if (D_800A10B0 & 0x40) {
            D_80097FD8 = 2;
            func_8000073C(D_80052E30);
            func_800007AC(D_80052E30);
        }
        if (!(D_800A10B0 & 2)) {
            D_80097FD8 = 1;
            func_8002762C(3, 0);
            func_800030F4();
            func_8000071C(1);
            func_8000073C(D_80052E0C);
            func_800007AC(D_80052E0C);
        }
    }
}
