#include "common.h"

/* identical to func_80020ED0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern s32 func_80027380(void);

/* Pending/current VI context (shared view in context.h as Nw2Obj80038860).
 * +0 flags: ready/feature bits (bit 0x20 toggled by func_80021130);
 * +4 aux; +8 pending mode pointer; +C control word copied from the mode. */
typedef struct {
    volatile s16 flags;
    s32 aux;
    void *volatile mode;
    volatile s32 control;
} S80038860;

extern S80038860 *D_80054BF4;

s32 func_80020DA0(void *arg0) {
    u32 v;

    v = func_80027380();
    if (v & 0x80) {
        *(s32 *)((u8 *)arg0 + 4) = (*(s32 *)((u8 *)arg0 + 4) | ((v >> 8) & 1)) & ~2;
    }
    return (v >> 8) & 1;
}

/* Install a new VI mode into the pending (D_80054BF4) VI context: store the
 * mode pointer, mark the context ready, then copy the mode's +4 control word.
 * The context update runs with interrupts disabled. */
void func_80038250(void *mode) {
    s32 savedMask;
    S80038860 *viNext;
    void *installedMode;

    savedMask = __osDisableInt();
    viNext = D_80054BF4;
    viNext->mode = mode;
    installedMode = viNext->mode;
    viNext->flags = 1;
    viNext->control = *(s32 *)((u8 *)installedMode + 4);
    __osRestoreInt(savedMask);
}
