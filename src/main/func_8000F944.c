#include "common.h"

typedef struct { s32 p0; s32 p4; } S8C;
typedef struct { s32 a, b, size, d; } T;
s32 func_800007D4(s32);
void func_8000093C(s32);
void func_80003BD0(T *, s32);
void func_80003C94(T *, s32, s32);

/* func_8000F944 - name: loadTexturePair(pair, texId, palId)
 *
 * Loads a texture and its palette from the game's resources into a pair of heap blocks: the texture into the block at
 * +0x00, the palette into the block at +0x04. An id of 0 leaves that half as it is.
 *
 * Terms:
 *   texture      a small picture that the graphics chip paints onto triangles: an 8-byte header, then the texels.
 *   palette      a colour table; the texture's texels are numbers into it (16 entries here).
 *   resource id  the number of a file in the ROM's resource table (func_80003BD0 finds it, func_80003C94 loads it).
 *   heap block   memory taken from the game's heap (func_800007D4) and given back with func_8000093C.
 *
 * A block is at least 0x808 bytes for the texture and 0x20 for the palette, so most pictures fit the block that is
 * already there. A larger one gets a new block every time, even when the old block was large enough, and the old one
 * is freed. It is func_8000C8CC without the kept texture size and without the grey mode.
 * Callers: func_80023E9C (setUpEffects: the 26 effect pictures D_80088198 and the pair D_80088AB8), func_800DDB10
 * (overlay 4), and func_801407C8_ovl5, func_80141034_ovl5 and func_80142C60_ovl5 (overlay 5).
 */
void func_8000F944(S8C *arg0, s16 arg1, s16 arg2) {
    T t1, t2, t3;

    if (arg1 != 0) {
        func_80003BD0(&t1, (u16)arg1);
        if (arg0->p0 != 0) {
            if (t1.size > 0x808) {
                func_8000093C(arg0->p0);
                arg0->p0 = 0;
                if (t1.size < 0x808) {
                    t1.size = 0x808;
                }
                arg0->p0 = func_800007D4(t1.size);
            }
        } else {
            if (t1.size < 0x808) {
                t1.size = 0x808;
            }
            arg0->p0 = func_800007D4(t1.size);
        }
        func_80003C94(&t3, (u16)arg1, arg0->p0);
    }
    if (arg2 != 0) {
        func_80003BD0(&t2, (u16)arg2);
        if (arg0->p4 != 0) {
            if (t2.size > 0x20) {
                func_8000093C(arg0->p4);
                arg0->p4 = 0;
                if (t2.size < 0x20) {
                    t2.size = 0x20;
                }
                arg0->p4 = func_800007D4(t2.size);
            }
        } else {
            if (t2.size < 0x20) {
                t2.size = 0x20;
            }
            arg0->p4 = func_800007D4(t2.size);
        }
        func_80003C94(&t3, (u16)arg2, arg0->p4);
    }
}
