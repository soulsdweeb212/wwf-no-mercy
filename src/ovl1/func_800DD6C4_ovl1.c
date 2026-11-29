#include "common.h"

typedef struct {
    u8 **items;
    u16 count;
    u16 pad;
} Tbl;

extern Tbl D_8003A4F8[];
extern u8 D_8003A59C[];

extern s32 func_800DD740_ovl1(s32);
extern s32 func_800DF3BC_ovl1(s32, s32);

/* Resolves the entry for id a and writes its variant-b record. */
void func_800DD6C4_ovl1(s32 a, s32 b) {
    func_800DF3BC_ovl1(func_800DD740_ovl1(a), b);
}
