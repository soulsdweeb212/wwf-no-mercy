#include "common.h"

/* identical to func_80020DF0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern s32 func_80027380(void);
extern void *D_80054BF0;
extern void *__osViNext;

/* Read the current VI framebuffer's +4 field with interrupts disabled. */
s32 func_80037E30(void) {
    s32 temp;
    s32 val;

    temp = __osDisableInt();
    val = *(s32 *)((u8 *)D_80054BF0 + 4);
    __osRestoreInt(temp);
    return val;
}

/* Update arg0's +4 status from the hardware VI status: when status bit 0x80 is set,
 * OR in the retrace bit (bit 8) and clear bit 1; return the retrace bit. */

/* Point the pending VI framebuffer at arg0, mark it ready and copy its +4 field. */

/* Set or clear bit 0x20 of the pending VI framebuffer's status, with interrupts off. */
