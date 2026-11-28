#include "common.h"

/* identical to calculateControllerPakDataCrc in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Computes the 5-bit CRC of an 11-bit Controller Pak block address. */
s32 calculateControllerPakAddressCrc(u16 arg0);
/* Computes the 8-bit CRC of a 32-byte Controller Pak data block. */
s32 func_8003749C(u8 *arg0){u32 crc=0,mask,i,b;for(i=32;i;i--,arg0++){mask=0x80;b=*arg0;for(;mask;mask>>=1){crc<<=1;if(b&mask){if(crc&0x100)crc^=0x84;else crc++;}else if(crc&0x100)crc^=0x85;}}for(;i<8;i++){crc<<=1;if(crc&0x100)crc^=0x85;}return crc&255;}
typedef struct Dispatch Dispatch;struct Dispatch{s32 f0,f4;s32 (*callback)(void*,s32,s32);};typedef struct{Dispatch *child;s32 pad[5];s32 f18,f1c,f20,f24,f28,f2c,f30;}Parent;
/* Dispatches messages to the child pointer: 1 sets the child, 4 resets the
 * parent state, 9 sets the pending flag, 7/8 store values; others are forwarded
 * to the child's callback. */
