#include "common.h"

typedef struct Part {
    char pad0[0x61];
    u8 unk61;
    u16 unk62;
    char pad64[0x10];
    char unk74[4];
} Part;

void func_80141D50_ovl3(s32, s32, void *);

void func_801426D8_ovl3(Part *part) {
    func_80141D50_ovl3(part->unk61, part->unk62, part->unk74);
}
