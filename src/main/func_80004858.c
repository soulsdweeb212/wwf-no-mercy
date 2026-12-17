#include "common.h"

s16 func_80003EB0(s16, s16);
s16 func_80003F84();
s32 func_80004054(s16);
s32 func_80004148(s16);
s32 func_800044D8(s16);
s32 func_80036600(void *, void *, s32);
s32 bcopy(void *, void *, s32);
extern char *D_80062C20;
extern s32 D_80062C24;
extern char D_80062DB0[];
extern s16 D_80062EA8;
extern s16 D_80062EAA;
extern char D_80062EB0[];
extern s16 D_80062FE4;
extern s16 D_80062FF0[];

/* func_80004858 - name: flashUpdateChunk(chunk, link)
 *
 * Like flashWriteChunk (func_8000461C), but first reads the page that holds the chunk now (D_80062FF0[chunk]) and,
 * when its bytes are the same as the image's (bcmp), keeps that page. Otherwise it writes the chunk to the next free
 * page. Returns the chunk's page, or -1.
 */
s16 func_80004858(s16 arg0, s16 arg1) {
    s32 s3 = -1;
    char *s2 = D_80062C20 + arg0 * 120;
    s16 s1 = D_80062FF0[arg0];
    s32 s0;
    s16 t;

    if (s1 != -1) {
        s0 = D_80062C24 - arg0 * 120;
        if (s0 >= 0x79) {
            s0 = 0x78;
        }
        func_80004148(s1);
        if (func_80036600(D_80062DB0, s2, s0) == 0) {
            s2 = 0;
            s3 = 0;
        }
    }
    if (s2 != 0) {
        bcopy(s2, D_80062EB0, 0x78);
        D_80062EA8 = arg1;
        D_80062EAA = arg0;
        if (s3 == -1) {
            while ((t = (s1 = func_80003F84())) != -1) {
                if ((s1 & 0x7F) == 0) {
                    if (func_80003EB0(D_80062FE4, t) >= 4 || func_800044D8(t) == -1) {
                        s1 = -1;
                        break;
                    }
                }
                s3 = func_80004054(s1);
                if (s3 != -1) break;
            }
        }
    }
    if (s3 == -1) s1 = -1;
    return s1;
}
