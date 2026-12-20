#include "common.h"

extern u8 D_80043630[];
extern u8 D_80043638[];
#ifdef TARGET_PC
/* PC: the header is port_decls.h's FlashHeader, whose marks and magic number lie where H's a, magic and b do. */
s32 func_80004368(FlashHeader *header) {
    s32 r = 0;
    u32 i;
    if (header->magic != 0x80721) {
        r = -1;
    } else {
        for (i = 0; i < 8; i++) {
            if (header->mark1[i] != D_80043630[i] || header->mark2[i] != D_80043638[i]) {
                r = -1;
                break;
            }
        }
    }
    return r;
}
#else
typedef struct { u8 p0[8]; u8 a[8]; s32 magic; u8 p1[4]; u8 b[8]; } H;
s32 func_80004368(H *h) {
    s32 r = 0;
    u32 i;
    if (h->magic != 0x80721) {
        r = -1;
    } else {
        for (i = 0; i < 8; i++) {
            if (h->a[i] != D_80043630[i] || h->b[i] != D_80043638[i]) {
                r = -1;
                break;
            }
        }
    }
    return r;
}
#endif
