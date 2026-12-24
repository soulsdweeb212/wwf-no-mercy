#include "common.h"

s32 func_8000AD94(s32, s32);
extern s32 D_800A4038[];
extern s32 D_800A8958[];

#ifdef TARGET_PC
/* PC: D_800A8958 has four entries (the costumes of entrants 0 to 3), and D_800A8968, an s16, follows it. For entrants
 * 2 and 3 the N64 reads entries 4 and 5, the words behind the array: at 0x800A8968 D_800A8968 and then two bytes, at
 * 0x800A896C four bytes. No code names or writes those six bytes (main's bss, so zero; inferred), so the words are
 * D_800A8968 in the upper half, and 0. The Guest Referee's opening view reaches entry 4. */
extern s16 D_800A8968;

#define COSTUME_ENTRIES 4

static s32 costume_word_as_n64_reads(s32 entry) {
    if (entry < COSTUME_ENTRIES) {
        return D_800A8958[entry];
    }
    if (entry == COSTUME_ENTRIES) {
        u32 upperHalf = (u16)D_800A8968;
        return (s32)(upperHalf << 16);
    }
    return 0;
}

s32 func_80109A34_ovl2(s32 arg0) {
    s32 wrestler = D_800A4038[arg0];
    s32 partner = func_8000AD94(wrestler, 0x22);
    if (D_800A4038[arg0 + 2] != partner) {
        return 0;
    }
    s32 partnerCostume = func_8000AD94(wrestler, 0x26);
    if (costume_word_as_n64_reads(arg0 + 2) != partnerCostume) {
        return 0;
    }
    return 1;
}
#else
s32 func_80109A34_ovl2(s32 arg0) {
    if (D_800A4038[arg0 + 2] == func_8000AD94(D_800A4038[arg0], 0x22) && D_800A8958[arg0 + 2] == func_8000AD94(D_800A4038[arg0], 0x26)) {
        return 1;
    }
    return 0;
}
#endif
