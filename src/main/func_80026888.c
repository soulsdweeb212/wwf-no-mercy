/* func_80026888 - name: mainLoop()
 *
 * The game's main loop, which runs forever. The game is split into overlays: pieces of code that take turns in the
 * same memory, because they do not all fit at once.
 *
 * Every pass loads overlay 1 first, then runs overlay 2 (title, entrances, results), overlay 3 (the menus), overlay 5
 * (create-a-wrestler) and overlay 4 (the match), each when the bits of D_800A10B0 allow it: 0x1 skips overlay 2, 0x8
 * skips overlay 3, 0x2 skips the match, 0x40 asks for overlay 5. D_80097FD8 says which one runs: 3, 0, 2 and 1 in
 * that order. Overlay 4 is loaded over overlay 1 and brings its own variables; the main program's stay.
 *
 * Worth knowing:
 *   - Two matches in a row with the same seed and settings play the same, but 155 variables of the main program
 *     differ before the second one's first frame (seen by running the ROM's code without menus in between). Its
 *     drawing differs at every frame: the tint table of display-list buffer 1 (func_80001918), and at the first frame
 *     also the split into graphics tasks (the work-block pool, func_80001340). Put back as they were, those two, the
 *     buffer number D_80043610 and the sound handle counter (func_800297AC) make the second match equal to the first
 *     in every frame (measured on the PC; the N64 keeps the same memory between passes, so it should do the same,
 *     inferred).
 *   - The loop can start the match in its first pass, with D_800A10B0 = 9 and the match's records made by hand, before
 *     overlays 1 to 3 have run: the match then starts with 12 heap blocks (pieces of the game's memory pool) in use,
 *     as on the natural route, and plays the same on every run (seen in Project64; PortPlanNoMercy.md section 8.2
 *     lists what to write). */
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
