#include "common.h"

s32 func_800E7188_ovl1(void);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800E75E0_ovl1 (it returns a u16) and D_800F87EC, the table of the six text banks;
 * D_800F8800 is its sixth entry. */
#define D_800F8800 D_800F87EC[5]
#else
s32 func_800E75E0_ovl1(s32, s32);
extern u8 *D_800F87EC[];
extern u8 *D_800F8800;
#endif
extern u16 *D_800F8804;

/* func_800E83A0_ovl1 - name: findText(group, index)
 *
 * The address of a text in the text banks (func_800E7188_ovl1 fetches them; NULL when that fails, or when both
 * arguments are negative). index < 0: text group of bank D_800F8800 (the sixth). Else the text number v, from
 * func_800E75E0_ovl1(group, index) or, for group < 0, D_800F8804[index]; bank v >> 9, entry v & 0x1FF.
 *
 * Terms:
 *   text bank   resource with 16-bit offsets at its start; text = bank + offset.
 */
void *func_800E83A0_ovl1(s32 arg0, s32 arg1) {
    s32 v;
    u8 *base;
    u16 *p1;

    if (func_800E7188_ovl1() == 0 || ((arg0 < 0) & (arg1 < 0))) {
        return NULL;
    }
    if (arg1 < 0) {
#ifdef TARGET_PC
        /* PC: the N64 adds the byte offset arg0 * 2 to the bank's address in an s32; the PC steps through the bank's
         * 16-bit offsets. */
        p1 = (u16 *)D_800F8800 + arg0;
#else
        p1 = (u16 *)(arg0 * 2 + (s32)D_800F8800);
#endif
        base = D_800F8800;
    } else {
        if (arg0 >= 0) {
            v = func_800E75E0_ovl1(arg0, arg1);
        } else {
            v = D_800F8804[arg1];
        }
#ifdef TARGET_PC
        /* PC: as above, in bank v >> 9. */
        p1 = (u16 *)D_800F87EC[v >> 9] + (v & 0x1FF);
#else
        p1 = (u16 *)((v & 0x1FF) * 2 + (s32)D_800F87EC[v >> 9]);
#endif
        base = D_800F87EC[v >> 9];
    }
    return base + *p1;
}
