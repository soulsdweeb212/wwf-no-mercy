#include "common.h"

extern s8 D_80144C1C[];
extern void func_8000CA18(void *, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010800 */
extern void func_80010800(s32, s32);
#endif
extern void func_800DC5A8(void *, void *);
typedef struct { u32 a; u32 b; } G;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DC52C */
s32 func_800DC52C(void *arg0);
#endif

void func_800DC6A4(void *arg0, s16 arg1, s16 arg2, s32 arg3);

void func_800DC75C(void *arg0, void *arg1);

#ifdef TARGET_PC
/* PC: arg0 is a model part (port.h's ModelPart) and arg1 a picture's and a palette's address (port.h's SpritePair). */
void func_800DC818(void *arg0, void *arg1) {
    ModelPart *part = arg0;
    part->tex = ((SpritePair *)arg1)->tex;
    part->pal = ((SpritePair *)arg1)->pal;
    func_8000CA18(arg0, 0, 0);
    part->tex = NULL;
    part->pal = NULL;
}
#else
void func_800DC818(void *arg0, void *arg1) {
    *(s32 *)((s8 *)arg0 + 0x20) = *(s32 *)arg1;
    *(s32 *)((s8 *)arg0 + 0x24) = *(s32 *)((s8 *)arg1 + 4);
    func_8000CA18(arg0, 0, 0);
    *(s32 *)((s8 *)arg0 + 0x20) = 0;
    *(s32 *)((s8 *)arg0 + 0x24) = 0;
}
#endif
