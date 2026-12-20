#include "common.h"

typedef struct { int a; char pad[0x1c]; unsigned short n; } B;
extern short func_80004B7C(short, short, short);
extern int D_80062C20;
extern unsigned int D_80062C24;
extern B D_80062CB0;
extern int D_80062CB4;
extern short D_80062FF0[];

/* func_80004DD8 - name: flashLoadImage()
 *
 * Reads the open save from the flash into the save image (D_80062C20, D_80062C24 bytes): every chunk from the last
 * to the first (func_80004B7C with the page that D_80062FF0 notes for it), the last one with the bytes left over
 * (D_80062C24 % 120, or a whole 120), the others with 120. Returns 1 without reading anything when the save counter
 * is 1 (a flash that func_80004CE4 has just made new), else the last read's result (0, or -1 when a page did not
 * read back right, which stops it); -1 when no save is open.
 *
 * Worth knowing:
 *   - The count of chunks comes from the header's +0x28.
 *   - It tests the u64 counter as two words: the high one 0 and the low one 1.
 */
int func_80004DD8(void) {
    int a1 = -1;
    short a2;
    unsigned short s1;
    short s0;
    B *p;

    if (D_80062C20 != 0) {
        p = &D_80062CB0;
        if (p->a == 0 && D_80062CB4 == 1) {
            a1 = 1;
        } else {
            s1 = p->n;
            a2 = D_80062C24 % 120;
            if (a2 == 0) {
                a2 = 120;
            }
            while ((short)s1 > 0) {
                s1--;
                s0 = s1;
                a1 = func_80004B7C(D_80062FF0[s0], s0, a2);
                if (a1 == -1) break;
                a2 = 120;
                if (s0 <= 0) break;
            }
        }
    }
    return a1;
}
