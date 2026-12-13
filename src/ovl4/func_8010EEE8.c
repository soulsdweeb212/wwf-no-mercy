#include "common.h"

typedef struct { s32 x, y, z; } V3i;
extern V3i D_80146100[];
extern V3i D_80146130[];
extern s32 D_8014D1F8[];
extern s32 D_8014D208[];

typedef struct Obj8010EEE8 {
    u8 pad0[0x8A];
    u16 flags;
    u8 pad8C[0xFC - 0x8C];
    V3i v;
    u8 pad108[4];
    s32 val;
} Obj8010EEE8;

void func_8010EEE8(Obj8010EEE8 *arg0, s32 arg1, s32 arg2) {
    s32 v;
    if (arg0->flags & 1) {
        arg0->v = D_80146130[arg1];
        v = D_8014D1F8[arg1];
    } else {
        arg0->v = D_80146100[arg1];
        v = D_8014D208[arg1];
    }
    if (arg2) arg0->val = v;
}
