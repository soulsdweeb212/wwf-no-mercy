#include "common.h"

#ifdef TARGET_PC
/* PC: the main program's D_8009EDA0 is port_decls.h's PadRecord[4], which does not keep the address that the N64 keeps
 * at +0: port 0's status record &D_80063388[0] (func_800056C0), libultra's OSContStatus (+0 the type, +2 the status,
 * +3 the error). This file reads its status byte (lw, then lbu 0x2), so on the PC it reads D_80063388[0] itself, as
 * func_800DA90C_ovl1 does. */
typedef struct ContStatus {
    u16 type;   /* N64 +0x00 */
    u8 status;  /* +0x02 */
    u8 error;   /* +0x03 */
} ContStatus;
_Static_assert(sizeof(ContStatus) == 4, "ContStatus keeps the N64's 4 bytes");
extern ContStatus D_80063388[4];
#else
typedef struct Obj {
    char pad0[2];
    u8 unk2;
} Obj;

extern Obj *D_8009EDA0;
#endif

s32 func_8013CC1C_ovl3(void) {
#ifdef TARGET_PC
    /* PC: port 0's status byte, as above. */
    return -(D_80063388[0].status == 1) | 0x200;
#else
    return -(D_8009EDA0->unk2 == 1) | 0x200;
#endif
}
