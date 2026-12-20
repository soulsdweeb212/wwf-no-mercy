#include "common.h"

extern s32 func_80004148(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80004368 and the flash page buffers D_80062CA8 and D_80062DA8 */
extern s32 func_80004368(u32 *);
#endif
extern void bcopy(void *, void *, s32);
extern void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, see above */
extern char D_80062CA8[];
extern u32 D_80062CB0;
extern u32 D_80062CB4;
extern s16 D_80062DAA;
extern u32 D_80062DB0;
extern u32 D_80062DB4;
#endif

/* func_800043D0 - name: flashFindNewestHeader()
 *
 * Clears the header buffer D_80062CA8, then reads every page of the flash (func_80004148) and copies each header
 * page of this game (number 0x4000, func_80004368) whose save counter is larger than the one in D_80062CA8 into
 * D_80062CA8. So the newest save's header ends up there. Returns 0 when it found one, else -1.
 *
 * Worth knowing:
 *   - It compares the u64 counters as two words: the high words first, the low words when those are equal.
 *   - Pages that do not read back right are skipped.
 */
#ifdef TARGET_PC
/* PC: the header and the page read are port_decls.h's FlashPage records, and the two save counters are compared half
 * by half by name (FlashSaveCounter), as the N64 compares the u64s' two u32s, the high half first. */
s32 func_800043D0(void) {
    s16 i;
    s32 ret = -1;
    FlashSaveCounter *readCount;
    FlashSaveCounter *openCount;
    bzero(&D_80062CA8, sizeof(FlashPage));
    for (i = 0; i < 0x3FE; i++) {
        if (func_80004148(i) == 0) {
            readCount = &D_80062DA8.data.header.saveCount;
            openCount = &D_80062CA8.data.header.saveCount;
            if (func_80004368(&D_80062DA8.data.header) == 0 && D_80062DA8.number == FLASH_PAGE_HEADER) {
                if (readCount->high > openCount->high
                    || (readCount->high == openCount->high && readCount->low > openCount->low)) {
                    bcopy(&D_80062DA8, &D_80062CA8, sizeof(FlashPage));
                    ret = 0;
                }
            }
        }
    }
    return ret;
}
#else
s32 func_800043D0(void) {
    s16 i;
    s32 ret = -1;
    u32 *p;
    u32 *q;
    bzero(D_80062CA8, 0x80);
    for (i = 0; i < 0x3FE; i++) {
        if (func_80004148(i) == 0) {
            p = &D_80062DB0;
            q = &D_80062CB0;
            if (func_80004368(p) == 0 && D_80062DAA == 0x4000) {
                if (*p > *q || (*p == *q && D_80062DB4 > D_80062CB4)) {
                    bcopy((char *)p - 8, (char *)q - 8, 0x80);
                    ret = 0;
                }
            }
        }
    }
    return ret;
}
#endif
