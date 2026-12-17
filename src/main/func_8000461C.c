#include "common.h"

extern short func_80003EB0(short, short);
extern short func_80003F84();
extern int func_80004054(int);
extern int func_800044D8(short);
extern int bcopy(int, void *, int);
extern int D_80062C20;
extern short D_80062EA8;
extern short D_80062EAA;
extern char D_80062EB0[];

/* func_8000461C - name: flashWriteChunk(chunk, link, firstPage)
 *
 * Writes chunk `chunk` of the save image (0x78 bytes at D_80062C20 + chunk * 0x78) to the next free page: builds
 * the page in D_80062EA8 (+0 link, +2 the chunk's number, +8 the bytes) and tries the pages that func_80003F84 hands
 * out until one takes it (func_80004054). Entering a new sector it erases it first (func_800044D8), and it gives up
 * when that sector lies 4 or more ahead of firstPage's. Returns the page written, or -1.
 *
 * Terms:
 *   link    what the caller puts in the page's first two bytes: the page of the chunk before (func_80004714 passes
 *           0x2000 for the first chunk, then each page it got back) (inferred: a chain the loader follows).
 */
short func_8000461C(short arg0, short arg1, short arg2) {
    short s1;

    bcopy(D_80062C20 + arg0 * 0x78, D_80062EB0, 0x78);
    D_80062EA8 = arg1;
    D_80062EAA = arg0;
    for (;;) {
        s1 = func_80003F84();
        if (s1 == -1) break;
        if (!(s1 & 0x7F)) {
            if (func_80003EB0(arg2, s1) >= 4) {
                s1 = -1;
                break;
            }
            if (func_800044D8(s1) == -1) {
                s1 = -1;
                break;
            }
        }
        if (func_80004054(s1) != -1) break;
    }
    return s1;
}
