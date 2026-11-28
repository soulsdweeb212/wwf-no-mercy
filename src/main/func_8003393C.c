#include "common.h"

/* identical to updateTriangleOscillator in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern f64 D_800562B8,D_800562C0,D_800562C8;
/* Advances a triangle-wave oscillator: phase (+0x14) steps by rate (+0x10)*arg1,
 * wraps by subtracting 4 when it exceeds 2, and returns amplitude(+0x1C) times
 * (|phase|-1). */
f32 func_8003393C(f32 *arg0,s32 arg1){
 f32 v,t;
 v=arg0[5]+arg0[4]*(f32)arg1; arg0[5]=v;
 if(D_800562B8<(f64)v) v=(f64)v-D_800562C0;
 arg0[5]=v;
 t=(v<0.0f)?-v:v;
 v=(f64)t-D_800562C8;
 return arg0[7]*v;
}
typedef struct {u8 b0,b1,b2,b3; u16 b4; s8 b6,b7;} ReadCmd;
extern ReadCmd D_8006A260[];
extern s32 D_8006A29C;
extern u8 D_80070A98;
/* Builds the controller read-command packet list D_8006A260 (0xFF/1/4/1 type
 * record plus a 0xFE terminator) for each active controller. */
