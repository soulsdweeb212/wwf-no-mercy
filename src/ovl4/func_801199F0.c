#include "common.h"

typedef struct P {
    char pad0[0x94];
    u16 unk94;
    char pad96[0x42];
    u16 unkD8;
    char padDA[0xE];
    u8 unkE8;
    char padE9[8];
    u8 unkF1;
    char padF2[6];
    u8 unkF8;
    u8 unkF9;
    char padFA[0x25E];
} P;
typedef struct Q {
    s32 unk0;
    char pad4[0x18];
} Q;
typedef struct R {
    char pad0[0x2464];
    Q ent[4];
} R;
extern P D_80159990[];
#ifdef TARGET_PC
/* PC: D_800A1974 names an address before the object at D_800A3DC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_800A3DC0[];
#define D_800A1974 (*(R *)((uptr)D_800A3DC0 - 0x244C))
#else
extern R D_800A1974;
#endif
extern s32 D_80097EC0;
extern s16 D_8009ED0C[];
extern u8 D_800A9358[];
extern u8 D_800A98C8[];
extern s32 D_800A9950;
extern u16 D_800BD4D0[];
extern s32 D_80159210;
extern s32 D_80159214;

s32 func_801199F0(s32 arg0) {
    s32 next;
    s32 count;
    s32 i;
    u8 v;

    if (D_80097EC0 & 0x4000) {
        if (((D_800A9950 & 0x100000) || (D_80097EC0 & 0x400000)) && (D_80159990[0].unk94 & 1)) {
            D_80159990[arg0].unkF8 = 0;
            D_80159990[arg0].unkD8 = 0;
            D_80159990[arg0].unkE8 = 0;
            return 0;
        }
        if (D_80097EC0 & 0x4000000) {
            next = D_80159990[arg0].unkF8 + 1;
            count = D_80159990[arg0].unkF9;
            if (next < count) {
                if (next == count - 1) {
                    D_80159990[arg0].unkF1 |= 4;
                }
                D_80159990[arg0].unkF8 = next;
                D_80159990[arg0].unkD8 = D_800BD4D0[next];
                D_80159990[arg0].unkE8 = D_800A9358[next];
                D_800A1974.ent[arg0].unk0 = next;
                return 1;
            }
            return 0;
        }
        if (D_80159214 < D_80159210) {
            D_80159990[arg0].unkF8 = D_80159214;
            D_80159990[arg0].unkD8 = D_800BD4D0[D_80159214];
            D_80159990[arg0].unkE8 = D_800A9358[D_80159214];
            i = D_80159214;
            v = D_800A98C8[i + 0x18];
            D_80159214 = i + 1;
            D_8009ED0C[arg0 + 2] = v;
            D_800A1974.ent[arg0].unk0 = i;
            return 1;
        }
    }
    D_80159990[arg0].unkF8 = 0;
    D_80159990[arg0].unkD8 = 0;
    D_80159990[arg0].unkE8 = 0;
    return 0;
}
