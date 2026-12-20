#include "common.h"

s16 func_80004534(s16);
s16 func_8000461C(s16, s16, s16);
extern u32 D_80062C24;
#ifdef TARGET_PC
/* PC: the header is port_decls.h's FlashPage D_80062CA8; D_80062CAA is its number, D_80062CC4 its first chunk's page
 * and D_80062CD0 its count of chunks (docs/port.md, "Names inside other objects"). */
#define D_80062CAA D_80062CA8.number
#define D_80062CC4 D_80062CA8.data.header.firstPage
#define D_80062CD0 D_80062CA8.data.header.chunkCount
#else
extern s16 D_80062CA8;
extern s16 D_80062CAA;
extern s16 D_80062CC4;
extern s16 D_80062CD0;
#endif

/* func_80004714 - name: flashWriteAllChunks(firstPage)
 *
 * Writes the whole save image to the flash from firstPage on: chunk 0 with the link 0x2000, then each further chunk
 * linked to the page of the one before (func_8000461C), and notes the count of chunks ((D_80062C24 + 0x77) / 120)
 * at the header's +0x28 and the first chunk's page at its +0x1C. When all are written, the header links to the last
 * chunk's page, is marked a header (0x4000) and is written too (func_80004534). Returns 0, or -1 when a write
 * failed.
 */
s16 func_80004714(s16 arg0) {
    s32 res = -1;
    s16 n;
    s16 cur;
    s16 i;

    n = (D_80062C24 + 0x77) / 120;
    D_80062CD0 = n;
    cur = func_8000461C(0, 0x2000, arg0);
    D_80062CC4 = cur;
    if (cur != res) {
        for (i = 1; i < n; i++) {
            cur = func_8000461C(i, cur, arg0);
            if (cur == -1) break;
        }
        if (cur != -1) {
#ifdef TARGET_PC
            /* PC: the header's link, to the last chunk's page (see above). */
            D_80062CA8.link = cur;
#else
            D_80062CA8 = cur;
#endif
            D_80062CAA = 0x4000;
            res = func_80004534(arg0);
        }
    }
    return res;
}
