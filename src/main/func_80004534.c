#include "common.h"

extern short func_80003EB0(short, short);
extern short func_80003F84();
extern int func_80004054(short);
extern int func_800044D8(short);
extern int bcopy(void *, void *, int);
extern char D_80062CA8[];
extern short D_80062CB0[];
extern char D_80062EA8[];

/* func_80004534 - name: flashWriteHeader(firstPage)
 *
 * Writes the header (D_80062CA8) to the next free page: notes that page at the header's +0x1E, copies the header
 * into the write buffer D_80062EA8 and writes it (func_80004054), trying the pages that func_80003F84 hands out
 * until one takes it. Entering a new sector it erases it first (func_800044D8). It gives up when no page is left,
 * when that sector lies 4 or more ahead of firstPage's (func_80003EB0) or when the erase fails. Returns 0, or -1.
 */
short func_80004534(short arg0) {
    int r = -1;
    short t;
    short *p = D_80062CB0;

    for (;;) {
        t = func_80003F84();
        if (t == -1) break;
        if (!(t & 0x7F)) {
            if (func_80003EB0(arg0, t) >= 4) {
                t = -1;
                break;
            }
            if (func_800044D8(t) == -1) {
                t = -1;
                break;
            }
        }
        p[11] = t;
        bcopy(D_80062CA8, D_80062EA8, 0x80);
        r = func_80004054(t);
        if (r != -1) break;
    }
    return r;
}
