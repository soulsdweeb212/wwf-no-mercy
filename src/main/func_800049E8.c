#include "common.h"

s16 func_80004534(s16);
s16 func_80004858(s16, s16);
extern u32 D_80062C24;
#ifdef TARGET_PC
/* PC: the header is port_decls.h's FlashPage D_80062CA8; D_80062CAA is its number and D_80062CD0 its count of chunks
 * (docs/port.md, "Names inside other objects"). */
#define D_80062CAA D_80062CA8.number
#define D_80062CD0 D_80062CA8.data.header.chunkCount
#else
extern s16 D_80062CA8;
extern s16 D_80062CAA;
extern s16 D_80062CD0;
#endif
extern s16 D_80062FE4;
extern s16 D_80062FF0[];

/* func_800049E8 - name: flashWriteChangedChunks()
 *
 * Like flashWriteAllChunks (func_80004714), for a save that is already on the flash: each chunk goes through
 * flashUpdateChunk (func_80004858), which keeps a chunk's page when its bytes have not changed and writes it to a
 * new page otherwise. Only when some chunk moved does it write a new header (linked to the page of the last chunk
 * that moved, func_80004534 with D_80062FE4); otherwise it returns 0. Returns 0, or -1 when a write failed.
 *
 * Worth knowing:
 *   - Chunk 0 is passed the header's link (the last chunk's page of the save before) instead of 0x2000, and each
 *     later chunk the page of the last chunk that moved: the new pages chain on to the old ones, and flashFindChunks
 *     (func_8000423C) keeps the first page it finds for each chunk (inferred: the newest).
 */
s16 func_800049E8(void) {
    s32 res = -1;
    s16 cnt = 0;
    s16 n;
    s16 cur;
    s16 r;
    s16 i;

    n = (D_80062C24 + 0x77) / 120;
    D_80062CD0 = n;
#ifdef TARGET_PC
    /* PC: the header's link, the last chunk's page (see above). */
    cur = D_80062CA8.link;
#else
    cur = D_80062CA8;
#endif
    r = func_80004858(0, cur);
    if (r != D_80062FF0[0]) {
        cur = r;
        cnt = 1;
    }
    if (r != res) {
        for (i = 1; i < n; i++) {
            r = func_80004858(i, cur);
            if (r != D_80062FF0[i]) {
                cur = r;
                cnt++;
            }
            if (r == -1) break;
        }
        if (cnt > 0) {
            if (r != -1) {
#ifdef TARGET_PC
                /* PC: the header's link, as above. */
                D_80062CA8.link = cur;
#else
                D_80062CA8 = cur;
#endif
                D_80062CAA = 0x4000;
                res = func_80004534(D_80062FE4);
            }
        } else {
            res = 0;
        }
    }
    return res;
}
