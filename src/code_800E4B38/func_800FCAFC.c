#include "common.h"

s32 func_80142CB4(void *, void *);
extern u8 *D_8016B8E8;
extern const f64 D_8014F840;

s32 func_800FCAFC(void) {
    struct { s32 a; f32 b; u8 pad[0x38]; } s;
    func_80142CB4(D_8016B8E8 + 0xFC, &s);
    if (s.a != -1 && s.b < D_8014F840 && s.a != 6) {
        return 1;
    }
    return 0;
}
