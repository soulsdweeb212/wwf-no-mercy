#include "common.h"

typedef struct Ent6 {
    u16 v;
    s8 a;
    s8 b;
    s8 c;
    s8 d;
} Ent6;
typedef struct Slot {
    u16 id;
    s16 types[4];
} Slot;
extern Slot *D_800442DC[];
extern s16 D_800442E4[];
extern s16 D_800443F8[];
extern s16 *D_80045500[];
void func_80005F50(u8 *, u64, s32, s32);

void func_800067CC(Ent6 *arg0, u8 *buf, u16 *arg2) {
    s16 i;
    s16 j;
    s16 n;
    s16 m;
    u16 x;
    s16 v;
    s16 k;
    s32 a;
    s32 want;
    s32 end;
    s16 *list;
    u16 val;
    s16 **lists;
    s16 *lo;
    s16 *hi;
    s16 *sizes;
    Slot *tbl;
    u64 bits;
    u64 t;

    for (i = 0; i < 0xB8; i++) {
        buf[i] = 0;
    }
    x = *arg2;
    if (x >= 2) {
        x = 0;
    }
    tbl = D_800442DC[(s16)x];
    func_80005F50(NULL, 0, 0, 0);
    while ((s16)tbl->id != -1) {
        end = -1;
        lo = D_800443F8;
        hi = D_800443F8 + 1;
        lists = D_80045500;
        v = arg0[(s16)tbl->id].v;
        val = arg0[(s16)tbl->id].v;
        if (v != 0) {
            for (i = 0; i < 4; i++) {
                k = tbl->types[i];
                if (v >= lo[k] && v < hi[k]) {
                    break;
                }
            }
            if (i >= 4) {
                val = 0;
                i = 0;
            }
        } else {
            i = 0;
        }
        do {
            list = lists[tbl->types[i]];
            j = 0;
        } while (0);
        a = list[0];
        want = (s16)val;
        while (a != end) {
            if (a == want) {
                break;
            }
            j++;
            a = list[j];
        }
        if (lists[tbl->types[i]][j] == end) {
            j = 0;
            val = 0;
        }
        t = arg0[(s16)tbl->id].a != 0;
        bits = t;
        if (arg0[(s16)tbl->id].b != 0) {
            bits |= 2;
        }
        if (arg0[(s16)tbl->id].c != 0) {
            bits |= 4;
        }
        bits = (bits << 2) | i;
        n = 0;
        i = 0;
        sizes = D_800442E4;
        for (; i < 4; i++) {
            if (tbl->types[i] != 0) {
                m = sizes[tbl->types[i]];
                if (n < m) {
                    n = m;
                }
            }
        }
        func_80005F50(buf, (bits << n) | j, (s16)(n + 5), 1);
        tbl++;
    }
}
