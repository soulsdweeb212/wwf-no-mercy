#include "common.h"

#ifdef TARGET_PC
/* PC: func_800E4AF0_ovl1 with the types of its definition (docs/port.md, "Prototypes on PC"). */
s32 func_800E4AF0_ovl1(u8 *p, s32 n);
#else
u32 func_800E4AF0_ovl1(s32, s32);
#endif

/* func_800E4B30_ovl1 - name: storeChecksum(sum, data, size)
 *
 * Stores the checksum of size bytes of data (func_800E4AF0_ovl1) into sum, its highest byte first.
 */
#ifdef TARGET_PC
/* PC: the data is an address, an s32 on the N64; port_decls.h declares it void *, because each caller passes a record
 * of its own. */
void func_800E4B30_ovl1(u8 *sum, void *data, s32 size) {
    u32 v = func_800E4AF0_ovl1(data, size);

    sum[0] = v >> 24;
    sum[1] = v >> 16;
    sum[2] = v >> 8;
    sum[3] = v;
}
#else
void func_800E4B30_ovl1(u8 *arg0, s32 arg1, s32 arg2) {
    u32 v = func_800E4AF0_ovl1(arg1, arg2);

    arg0[0] = v >> 24;
    arg0[1] = v >> 16;
    arg0[2] = v >> 8;
    arg0[3] = v;
}
#endif
