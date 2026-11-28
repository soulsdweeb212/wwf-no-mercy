#include "common.h"

typedef struct {
    s32 unk0;
    s32 count;
    s32 unk8;
    s32 *ptrs[7];
    s32 relocated;
} Hdr;

typedef struct {
    s32 flags;
    s32 unk4;
    u8 pad8[0x34 - 0x8];
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x44 - 0x3C];
    s32 unk44;
    u8 pad48[0x74 - 0x48];
    Hdr *hdr;
    u8 pad78[0x80 - 0x78];
    s32 unk80;
    u8 pad84[0x88 - 0x84];
    s32 unk88;
    s32 unk8C;
    u8 pad90[0xD2 - 0x90];
    u8 unkD2;
    u8 padD3[0x13C - 0xD3];
} Obj;

void func_80029470(Obj *);
s32 func_800295AC(Hdr *, s32);
extern Obj *D_8008D28C;
extern s32 D_8008D2A0;
extern s32 D_8008D2A8;

static inline void relocate(s32 *p, s32 n, Hdr *base) {
    s32 i;
    s32 b = (s32)base;

    for (i = 0; i < n; i++) {
        if (p[i] != 0) {
            p[i] += b;
        }
    }
}

s32 func_80029A04(Hdr *hdr) {
    s32 i;
    s32 count;
    s32 id;
    Obj *obj;
    Hdr *base;

    count = hdr->count;
    base = hdr;
    if (hdr->relocated == 0) {
        hdr->relocated = 1;
        relocate((s32 *)hdr->ptrs, 7, base);
        relocate(hdr->ptrs[0], count, base);
        relocate(hdr->ptrs[1], count, base);
        relocate(hdr->ptrs[2], count, base);
    }
    id = D_8008D2A0++;
    obj = &D_8008D28C[func_800295AC(hdr, -1)];
    func_80029470(obj);
    obj->unkD2 = 1;
    obj->hdr = hdr;
    obj->flags |= 3;
    obj->unk4 = obj->unk80 = (s32)hdr->ptrs[6];
    obj->unk44 = id;
    for (i = 0; i < count; i++) {
        if (hdr->ptrs[0][i] != 0) {
            obj = &D_8008D28C[func_800295AC(hdr, i)];
            func_80029470(obj);
            obj->unkD2 = 1;
            obj->hdr = hdr;
            obj->flags |= 1;
            obj->unk38 = obj->unk8C = hdr->ptrs[1][i];
            obj->unk34 = obj->unk88 = hdr->ptrs[2][i];
            obj->unk4 = obj->unk80 = hdr->ptrs[0][i];
            obj->unk44 = id;
        }
    }
    D_8008D2A8 = 0;
    return id;
}
