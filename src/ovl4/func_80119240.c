#include "common.h"

typedef struct S800A1974 {
    char pad0[0x244E];
    u8 unk244E;
    char pad244F[0x13];
    u8 unk2462;
} S800A1974;

#ifdef TARGET_PC
/* PC: D_800A1974 names an address before the object at D_800A3DC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_800A3DC0[];
#define D_800A1974 (*(S800A1974 *)((uptr)D_800A3DC0 - 0x244C))
#else
extern S800A1974 D_800A1974;
#endif

s32 func_80119240(void) {
    return D_800A1974.unk244E + D_800A1974.unk2462;
}
