#include "common.h"

extern short func_80003EB0(short, short);
extern short func_80003F84();
extern int func_80004054(short);
extern int func_800044D8(short);
extern int bcopy(void *, void *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares the flash page buffers D_80062CA8 and D_80062EA8 */
extern char D_80062CA8[];
extern short D_80062CB0[];
extern char D_80062EA8[];
#endif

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
#ifdef TARGET_PC
    /* PC: the header of port_decls.h's FlashPage D_80062CA8; the N64's p[11] is its headerPage (+0x1E of the page). */
    FlashHeader *header = &D_80062CA8.data.header;
#else
    short *p = D_80062CB0;
#endif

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
#ifdef TARGET_PC
        /* PC: the same steps by the header's fields (see above). */
        header->headerPage = t;
        bcopy(&D_80062CA8, &D_80062EA8, sizeof(FlashPage));
#else
        p[11] = t;
        bcopy(D_80062CA8, D_80062EA8, 0x80);
#endif
        r = func_80004054(t);
        if (r != -1) break;
    }
    return r;
}
