#include "common.h"

/* identical to loadRspTask in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct {u32 type,flags;void *boot;u32 bootSize;void *ucode;u32 ucodeSize;void *data;u32 dataSize;void *stack;u32 stackSize;void *output;void *outputSize;void *input;u32 inputSize;u32 *yield;u32 yieldSize;} Task20B;
extern Task20B D_8008E6F0;
void bcopy(void *,void *,s32);void *func_80034AE0(void *);void func_80034440(void *,s32);void func_8003E300(s32);s32 func_8003E310(s32);s32 func_8003E340(s32,s32,void *,s32);s32 func_8003E2D0(void);
/* Build and submit an RSP task: copy the caller's task into the shared DMA
 * buffer D_8008E6F0, virtual-to-physical-translate every data pointer, fold a
 * yield task's data/ucode into it, then run the SP DMA boot sequence (halt,
 * wait for status, load the task header, then load the boot image). */
void func_80036FE0(Task20B *task){Task20B *dmaTask=&D_8008E6F0;
bcopy(task,dmaTask,64);
if(dmaTask->ucode)dmaTask->ucode=func_80034AE0(dmaTask->ucode);if(dmaTask->data)dmaTask->data=func_80034AE0(dmaTask->data);if(dmaTask->stack)dmaTask->stack=func_80034AE0(dmaTask->stack);if(dmaTask->output)dmaTask->output=func_80034AE0(dmaTask->output);if(dmaTask->outputSize)dmaTask->outputSize=func_80034AE0(dmaTask->outputSize);if(dmaTask->input)dmaTask->input=func_80034AE0(dmaTask->input);if(dmaTask->yield)dmaTask->yield=func_80034AE0(dmaTask->yield);
if(dmaTask->flags&1){dmaTask->data=dmaTask->yield;dmaTask->dataSize=dmaTask->yieldSize;task->flags&=~1;if(dmaTask->flags&4)dmaTask->ucode=*(void**)((u32)task->yield+0xBFC|0xA0000000);}
func_80034440(dmaTask,64);func_8003E300(0x2B00);do{}while(func_8003E310(0x04001000)==-1);do{}while(func_8003E340(1,0x04000FC0,dmaTask,64)==-1);do{}while(func_8003E2D0());do{}while(func_8003E340(1,0x04001000,dmaTask->boot,dmaTask->bootSize)==-1);
}
