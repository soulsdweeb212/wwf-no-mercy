#include "common.h"

/* identical to func_8002AD04 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct {
    u8 **items;
    u16 count;
    u16 pad;
} Tbl;

extern Tbl D_8003A4F8[];
extern u8 D_8003A59C[];

#ifndef TARGET_PC /* on PC, port_decls.h declares them, with the types of their definitions */
extern s32 func_8000AE78(s32);
extern s32 func_8000B4B8(s32, s32);
#endif

/* func_8000B530: finds the record of id a and costume b (func_8000B4B8 of the id's row). It writes nothing.
 * Suggested name: costumeRecordOfId(id, costume).
 * It is declared to return nothing, but its callers use the record's address: the last call leaves it in v0. */
#ifdef TARGET_PC
/* PC: the N64 function returns nothing, but func_8000B4B8, its last call, leaves the record's address in v0, and the
 * callers read it there: in the asm no instruction after the jal to func_8000B4B8 writes v0 (b reaches that call
 * through s0). The PC returns that address. */
u8 *func_8000B530(s32 a, s32 b) {
    return (u8 *)func_8000B4B8(func_8000AE78(a), b);
}
#else
void func_8000B530(s32 a, s32 b) {
    func_8000B4B8(func_8000AE78(a), b);
}
#endif

/* Returns the variant-b record address (0x19 bytes in) for id a. */
