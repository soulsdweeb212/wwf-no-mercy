#include "common.h"

/* identical to func_8002E674 (matched), with its names changed by decompdecomp */
typedef struct Msg { struct Msg *next; s32 f4; s16 f8; u16 fA; s32 fC; s32 f10; } Msg;
typedef struct Gl { char pad[0x1C]; s32 f1C; char pad2[0x0C]; Msg *free; } Gl;
typedef struct Obj { char pad[8]; char *p8; char pad2[0x12]; u16 f1A; } Obj;
extern Gl *D_80053740;
extern Msg *func_8002E648();
extern s32 func_8002E774();
extern void func_8002C4E8();

void func_800340C8(Msg *m) {
    m->next = D_80053740->free;
    D_80053740->free = m;
}



