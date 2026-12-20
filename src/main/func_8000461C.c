#include "common.h"

extern short func_80003EB0(short, short);
extern short func_80003F84();
#ifdef TARGET_PC
/* PC: func_80004054 with the type of its definition, which takes an s16 (docs/port.md, "Prototypes on PC"). */
s32 func_80004054(s16);
#else
extern int func_80004054(int);
#endif
extern int func_800044D8(short);
#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). port_decls.h declares
 * D_80062C20, the address of the flash save image (an int on the N64). */
void *bcopy(const void *, void *, s32);
#else
extern int bcopy(int, void *, int);
extern int D_80062C20;
#endif
#ifdef TARGET_PC
/* PC: the page to write is port_decls.h's FlashPage D_80062EA8; D_80062EAA is its number and D_80062EB0 its bytes
 * (docs/port.md, "Names inside other objects"). */
#define D_80062EAA D_80062EA8.number
#define D_80062EB0 D_80062EA8.data.bytes
#else
extern short D_80062EA8;
extern short D_80062EAA;
extern char D_80062EB0[];
#endif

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
#ifdef TARGET_PC
    /* PC: the page's link (see above). */
    D_80062EA8.link = arg1;
#else
    D_80062EA8 = arg1;
#endif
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
