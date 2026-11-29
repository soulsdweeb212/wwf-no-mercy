#include "common.h"

/* identical to setAudioStreamRegionParameter in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct {u32 start,end; s16 f8,fA,fC,padE; f32 rate; s32 f14,f18; f32 f1C; s16 *f20; s32 f24;} AudioRegionF874;
typedef struct {u8 pad[0x20]; AudioRegionF874 *regions;} AudioObjectF874;
extern s32 *D_80053740;
void func_800308F0(void *);
/* Set one parameter of an audio stream region from *src. `sel` packs the region
 * index (sel-2)/8 and the field (sel-2)%8: fields 0/1 set the region's 8-aligned
 * start/end, 3/2/4 set the small flags, 5 converts a milli-rate into the region
 * rate, 6 scales a byte by the region span, and 7 writes through the region's
 * callback pointer and notifies it. */
s32 func_800331B8(AudioObjectF874 *obj,s32 sel,s32 *src) {
 s32 field=(sel-2)%8;
 s32 value;
 sel=(sel-2)/8;
 value=*src;
 switch(field) {
 case 0: obj->regions[sel].start=value&~7; break;
 case 1: obj->regions[sel].end=value&~7; break;
 case 3: obj->regions[sel].f8=value; break;
 case 2: obj->regions[sel].fA=value; break;
 case 4: obj->regions[sel].fC=value; break;
 case 5: obj->regions[sel].rate=((f32)value/1000.0f)*2.0/(f64)D_80053740[17]; break;
 case 6: obj->regions[sel].f1C=((f32)value/173123.404906676)*(obj->regions[sel].end-obj->regions[sel].start); break;
 case 7: if(obj->regions[sel].f20) { *obj->regions[sel].f20=value; func_800308F0(obj->regions[sel].f20); } break;
 }
 return 0;
}
