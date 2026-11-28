#include "common.h"

typedef union Nib {
    struct {
        u8 hi : 4;
        u8 lo : 4;
    } n;
    u8 b;
} Nib;
typedef struct Tex {
    char pad0[2];
    u8 unk2;
    char pad3[3];
    u8 unk6;
    u8 unk7;
    Nib data[1];
} Tex;
typedef struct Spr {
    char pad0[8];
    s16 unk8;
    char padA[0x16];
    Tex *unk20;
    Nib *unk24;
} Spr;
typedef struct FileInfo {
    s32 unk0;
    s32 unk4;
    s32 size;
    s32 unkC;
} FileInfo;
typedef struct FileInfo2 {
    s32 unk0[6];
} FileInfo2;
extern u16 D_80047EB0;
Tex *func_800007D4(s32);
void func_8000093C(void *);
void func_80003BD0(FileInfo *, u16);
void func_80003C94(void *, u16, void *);
void func_8000C674(void *, u16);

void func_8000CEEC(Spr *spr, s16 tex, s16 pal, u8 off, u8 n, u8 start, u8 mode) {
    FileInfo info;
    FileInfo sp20;
    FileInfo2 sp30;
    Tex *buf1;
    Tex *buf2;
    u32 w, h;
    u32 x, y;
    Nib *s;
    Nib *d;
    u16 *pal1;
    u8 t;
    u8 v;
    u8 c;
    s32 limit;
    s16 cnt;

    if (spr->unk20->unk2 != 1 && tex != 0 && pal != 0) {
        func_80003BD0(&info, tex);
        buf1 = func_800007D4(info.size);
        func_80003C94(&sp20, tex, buf1);
        func_80003BD0(&info, pal);
        buf2 = func_800007D4(info.size);
        func_80003C94(&sp30, pal, buf2);
        w = 1 << buf1->unk6;
        h = 1 << buf1->unk7;
        if (w == spr->unk8 && buf1->unk2 != 1) {
            s = buf1->data;
            d = spr->unk20->data;
            pal1 = (u16 *)spr->unk24;
            for (y = 0; y < h; y++) {
                for (x = 0; x < w >> 1; x++) {
                    if (mode == 0) {
                        if (pal1[d->n.hi] == 0) {
                            v = off + s->n.hi;
                            if (v >= 0x10) {
                                v = 0xF;
                            }
                            d->b = (d->b & 0xF) | (v << 4);
                        }
                        if (pal1[d->n.lo] == 0) {
                            v = off + s->n.lo;
                            if (v >= 0x10) {
                                v = 0xF;
                            }
                            t = d->b & 0xF0;
                            d->b = t | v;
                        }
                    } else {
                        c = s->n.hi;
                        if (((u16 *)buf2)[c] != 0) {
                            v = off + c;
                            if (v >= 0x10) {
                                v = 0xF;
                            }
                            d->b = (d->b & 0xF) | (v << 4);
                        }
                        c = s->n.lo;
                        if (((u16 *)buf2)[c] != 0) {
                            v = off + c;
                            if (v >= 0x10) {
                                v = 0xF;
                            }
                            t = d->b & 0xF0;
                            d->b = t | v;
                        }
                    }
                    s++;
                    d++;
                }
            }
            s = (Nib *)buf2 + start * 2;
            d = spr->unk24 + off * 2;
            if (info.size < n) {
                n = info.size / 2;
            }
            n *= 2;
            limit = 0x20 - off * 2;
            cnt = limit;
            if (n < limit) {
                cnt = n;
            }
            for (x = 0; x < cnt; x++) {
                d->b = s->b;
                s++;
                d++;
            }
            d = spr->unk24 + off * 2;
            if (D_80047EB0 == 1) {
                func_8000C674(d, cnt >> 1);
            }
        }
        func_8000093C(buf2);
        func_8000093C(buf1);
    }
}
