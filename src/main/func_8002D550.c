#include "common.h"

/* identical to setAudioRegionParameter in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Set one field of audio region (arg1-2)/8 in object arg0 from *arg2.
 * (arg1-2)%8 selects the field: 0 start, 1 end, 2 fA, 3 f8, 4 fC,
 * 5 playback rate (scaled by the sample rate D_80053414[16]),
 * 6 pitch/rate scale over the region length, 7 the tweak value written
 * through the region's parameter pointer (then re-applied). Returns 0. */
typedef struct { u32 start, end; s16 f8, fA, fC, padE; f32 rate; s32 f14, f18; f32 f1C; s16 *f20; s32 f24; } AudioRegion19;
typedef struct { u8 pad[0x20]; AudioRegion19 *regions; } AudioObject19;
extern s32 *D_80053414;
void func_800308F0(void *);
s32 func_8002D550(AudioObject19 *arg0, s32 arg1, s32 *arg2) {
    s32 fieldIndex = (arg1 - 2) % 8;
    s32 newValue;
    arg1 = (arg1 - 2) / 8;
    newValue = *arg2;
    switch (fieldIndex) {
    case 0: arg0->regions[arg1].start = newValue & ~7; break;
    case 1: arg0->regions[arg1].end = newValue & ~7; break;
    case 3: arg0->regions[arg1].f8 = newValue; break;
    case 2: arg0->regions[arg1].fA = newValue; break;
    case 4: arg0->regions[arg1].fC = newValue; break;
    case 5: arg0->regions[arg1].rate = ((f32)newValue / 1000.0f) * 2.0 / (f64)D_80053414[16]; break;
    case 6: arg0->regions[arg1].f1C = ((f32)newValue / 173123.404906676) * (arg0->regions[arg1].end - arg0->regions[arg1].start); break;
    case 7: if (arg0->regions[arg1].f20) { *arg0->regions[arg1].f20 = newValue; func_800308F0(arg0->regions[arg1].f20); } break;
    }
    return 0;
}
