#include "common.h"

/* identical to func_800011D4 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void func_80090000(void);

/* No-op stub (calls func_80090000). */
void func_8000082C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern void func_80021F60(void *, s32);
extern void func_80021A50(void *);
extern u8 D_8003DDB8[];
extern u8 D_8003DDBC, D_8003DDBD, D_8003DDBE, D_8003DDBF, D_8003DDC0, D_8003DDC1;
extern s32 D_8003DDC4, D_8003DDC8;

/* Lazily initializes the D_8003DDB8 control block (magic 0xA8000000 and its
 * field defaults) and returns its address. */
void *func_80000A40(void);

extern s32 func_8001C740(s32);

/* Unlinks arg1 from arg0's +0x260 listener list under the message lock. */
void func_80000D80(u8 *arg0, u8 *arg1);

extern s32 func_80036CD0(u8 *, s32, s32);
extern s32 func_80037E30(void);
extern s32 func_80037E70(void);
extern u8 D_8005D528[];

/* Blocks until the RSP queue is empty and neither of the two task ids equals the
 * object's +0xC value. */
void func_800012B0(u8 *arg0) {
    s32 v = *(s32 *)(arg0 + 0xC);
    while (func_80036CD0(D_8005D528, 0, 0) != -1) { }
    for (;;) {
        if (func_80037E30() == v || func_80037E70() == v) {
            func_80036CD0(D_8005D528, 0, 1);
        } else break;
    }
}
