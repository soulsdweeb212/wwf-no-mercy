#include "common.h"

/* identical to resetControllers in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_800A10E4;
typedef struct {u16 type;u8 status,error;} Status216;
extern u8 D_800A9C30[];
void func_80037394(void); void func_80037400(void); void func_8003AB8C(s32);s32 func_80037290(s32,void*); s32 func_80036CD0(void*,void*,s32); void func_8003AC30(u8*,Status216*);
/* Resets and polls all controllers: issues the reset/read sequence up to three
 * times until every controller reports "no error" (status bit 4 clear), then
 * builds the connected-controller bitmask from the entries that responded
 * (error 0, status bit 1) into *out. Returns the last read result. */
s32 func_8003AA10(void *queue,u8 *out){
Status216 data[4]; s32 msg; u8 pattern; s32 i,ret; u8 bits=0; s32 retry=3;
func_80037394();
do{func_8003AB8C(0);func_80037290(1,D_800A9C30);func_80036CD0(queue,&msg,1);ret=func_80037290(0,D_800A9C30);func_80036CD0(queue,&msg,1);func_8003AC30(&pattern,data);
for(i=0;i<D_800A10E4;i++){if(!(data[i].status&4)){retry--;break;}}
retry &= -(i!=D_800A10E4);
}while(retry>0);
for(i=0;i<D_800A10E4;i++){if(data[i].error==0 && (data[i].status&1)) bits|=1<<i;}
func_80037400();*out=bits;return ret;
}
