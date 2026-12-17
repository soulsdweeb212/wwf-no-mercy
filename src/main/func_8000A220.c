#include "common.h"

#ifdef TARGET_PC
/* PC: the type of func_80008214's definition, and D_8009EDD8 is the address of a heap block (func_8000A5C4 frees it). */
void func_80008214(u8 *);
extern u8 *D_8009EDD8;
#else
s32 func_80008214(u32);
extern u32 D_8009EDD8;
#endif

/* func_8000A220 - name: textSlotMarkFree(slot)
 *
 * Marks a text slot to be freed: its text becomes -1, and a text kept in the block D_8009EDD8 is given back
 * (func_80008214).
 */
#ifdef TARGET_PC
/* PC: arg0 points to a text slot's first word, its text: an address or a number, a uptr in port_decls.h's TextSlot. A
 * text inside the block D_8009EDD8 is handed to func_80008214 as an address. The slot is then marked with -1, as wide
 * as the word, which func_8000A280 looks for. */
void func_8000A220(uptr *arg0) {
    uptr ptr;

    ptr = *arg0;
    if (ptr != 0) {
        if ((ptr >= (uptr)D_8009EDD8) && (ptr < (uptr)(D_8009EDD8 + 0xDC0))) {
            func_80008214((u8 *)ptr);
        }
        *arg0 = (uptr)-1;
    }
}
#else
void func_8000A220(u32 *arg0) {
    u32 ptr;

    ptr = *arg0;
    if (ptr != 0) {
        if ((ptr >= (u32) D_8009EDD8) && (ptr < (u32) (D_8009EDD8 + 0xDC0))) {
            func_80008214(ptr);
        }
        *arg0 = -1U;
    }
}
#endif
