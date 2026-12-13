#include "common.h"

typedef struct Tex {
    char pad0[6];
    u8 unk6;
    u8 unk7;
    u8 data[1];
} Tex;
typedef struct Spr {
    char pad0[8];
    s16 unk8;
    s16 unkA;
#ifdef TARGET_PC
    /* PC: the record is a model part (port.h's ModelPart). */
    char padC[offsetof(ModelPart, tex) - 0xC];
#else
    char padC[0x14];
#endif
    Tex *unk20;
    u8 *unk24;
} Spr;
typedef struct FileInfo {
    s32 unk0;
    s32 unk4;
    s32 size;
    s32 unkC;
} FileInfo;
extern u16 D_80047EB0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
Tex *func_800007D4(s32);
#endif
void func_8000093C(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0, func_80003C94 and func_8000C674 */
void func_80003BD0(FileInfo *, u16);
void func_80003C94(FileInfo *, u16, void *);
void func_8000C674(void *, u16);
#endif

#ifdef TARGET_PC
/* PC: the callers have views of their own of the record. */
void func_8000CAF8(void *part, s16 tex, s16 pal, u8 off, u8 n, s8 a, s8 b) {
    Spr *spr = part;
#else
void func_8000CAF8(Spr *spr, s16 tex, s16 pal, u8 off, u8 n, s8 a, s8 b) {
#endif
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor, which the N64 callers give a buffer for in a0. */
    ResDesc info;
#else
    FileInfo info;
    FileInfo sp20;
    FileInfo sp30;
#endif
    Tex *buf1;
    u16 *buf2;
    s16 w, h;
    s16 h2;
    s16 rows;
    s16 height;
    u32 x, y;
    u8 *d;
    u8 *s;
    u8 v;
    s8 c2;
    s8 a2;
    s32 limit;

    a2 = a;
    if (b < 0) {
        b = 0;
    }
    c2 = b;
    if (tex != 0 && pal != 0) {
        func_80003BD0(&info, tex);
        buf1 = func_800007D4(info.size);
#ifdef TARGET_PC
        func_80003C94(tex, buf1);
#else
        func_80003C94(&sp20, tex, buf1);
#endif
        func_80003BD0(&info, pal);
        buf2 = (u16 *)func_800007D4(info.size);
#ifdef TARGET_PC
        func_80003C94(pal, buf2);
#else
        func_80003C94(&sp30, pal, buf2);
#endif
        w = 1 << buf1->unk6;
        h = 1 << buf1->unk7;
        h2 = h;
        if (w == spr->unk8 && a <= spr->unkA) {
            height = spr->unkA;
            if (b == 0) {
                rows = a;
                if (rows < 0) {
                    rows = -rows;
                }
                rows = height - rows;
                if (h < rows) {
                    rows = h2;
                }
            } else {
                rows = height - b;
                if (rows < 0) {
                    rows = 0;
                }
            }
            d = spr->unk20->data;
            s = buf1->data;
            if (c2 == 0) {
                if (a2 >= 0) {
                    d += a2 * w;
                } else {
                    s -= a2 * (w / 2);
                }
            } else {
                s += c2 * (w / 2);
                d += c2 * w;
            }
            for (y = 0; y < rows; y++) {
                for (x = 0; x < w / 2; x++) {
                    v = *s >> 4;
                    if (v > n - 1) {
                        v = n - 1;
                    }
                    if (buf2[v] != 0) {
                        *d = v + off;
                    }
                    d++;
                    v = *s & 0xF;
                    if (v > n - 1) {
                        v = n - 1;
                    }
                    if (buf2[v] != 0) {
                        *d = v + off;
                    }
                    d++;
                    s++;
                }
            }
            n *= 2;
            s = (u8 *)buf2;
            d = spr->unk24 + off * 2;
            if (info.size < n) {
                n = info.size;
            }
            limit = 0x200 - off * 2;
            rows = limit;
            if (n < limit) {
                rows = n;
            }
            for (x = 0; x < rows; x++) {
                *d++ = *s++;
            }
            d = spr->unk24 + off * 2;
            if (D_80047EB0 == 1) {
#ifdef TARGET_PC
                func_8000C674((u16 *)d, rows / 2);
#else
                func_8000C674(d, rows / 2);
#endif
            }
        }
        func_8000093C(buf2);
        func_8000093C(buf1);
    }
}
