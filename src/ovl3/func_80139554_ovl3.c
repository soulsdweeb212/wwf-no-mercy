#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
} Res;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
    u8 unkF[0xD];
    Res unk1C;
} Team;

typedef struct {
    s32 unk0;
    u8 pad4[0x18];
} Row;

typedef struct {
    u8 pad0[0x2464];
    Row unk2464[4];
} S800A1974;

void func_80109FF4_ovl3(Res *, s32);
extern u16 D_800BD4D0[];
extern s8 D_800BD5A1;    /* D_800BD4D0 + 0xD1 */
extern Team D_800BD5A8[]; /* D_800BD4D0 + 0xD8 */
#ifdef TARGET_PC
/* PC: +0x2464 of D_800A1974 (0x244C bytes) is +0x18 of the rows of D_800A3DC0, a variable of its own (port_decls.h's
 * EntrantRow). */
extern EntrantRow D_800A3DC0[4];
#else
extern S800A1974 D_800A1974;
#endif
extern u8 D_800A9358[];

void func_80139554_ovl3(s32 arg0) {
    Team *t = &D_800BD5A8[D_800BD5A1];
    s32 n;

    func_80109FF4_ovl3(&t->unk1C, arg0);
    if ((t->unkE == 2) & (arg0 != 5)) {
#ifdef TARGET_PC
        /* PC: +0x18 of row arg0 - 1 of D_800A3DC0 (see above). */
        n = D_800A3DC0[arg0 - 1].unk18;
#else
        n = D_800A1974.unk2464[arg0 - 1].unk0;
#endif
        t->unk1C.unk4 = D_800BD4D0[n];
        t->unk1C.unk2 = D_800A9358[n] + 1;
    }
}
