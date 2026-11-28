#include "common.h"

typedef struct {
    s16 value;
    u8 f2;
    u8 f3;
    u8 f4;
} Slot;

typedef struct {
    s16 id;
    s16 types[4];
} Entry;

u64 bits_read(void *, s32, s32);
extern Entry *D_800442DC[];
extern s16 D_800442E4[];
extern u16 *D_80045500[];

void func_800075DC(void *stream, Slot *slots, s16 *sel) {
    s16 i;
    s16 n;
    Entry *e;
    u64 val;
    u64 mask;
    u32 flags;
    s16 v;

    for (i = 0; i < 0x124; i++) {
        slots[i].value = 0;
        slots[i].f2 = 0;
        slots[i].f3 = 0;
        slots[i].f4 = 0;
    }
    bits_read(0, 0, 0);
    e = D_800442DC[*sel];
    n = 0;
    while (e->id != -1) {
        for (i = 0; i < 4; i++) {
            if (n < D_800442E4[e->types[i]]) {
                n = D_800442E4[e->types[i]];
            }
        }
        val = bits_read(stream, n + 5, 1);
        mask = 0;
        for (i = 0; i < n; i++) {
            mask <<= 1;
            mask |= 1;
        }
        v = D_80045500[e->types[(val >> n) & 3]][(s16)(val & mask)];
        slots[e->id].value = v;
        flags = val >> (n + 2);
        if (flags & 1) {
            slots[e->id].f2 = 1;
        }
        if (flags & 2) {
            slots[e->id].f3 = 1;
        }
        if (flags & 4) {
            slots[e->id].f4 = 1;
        }
        e++;
        n = 0;
    }
}
