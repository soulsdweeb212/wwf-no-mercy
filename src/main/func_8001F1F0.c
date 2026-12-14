#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode; port_decls.h declares the array. */
typedef SceneNode E;
#else
typedef struct { u8 pad[0x18]; u8 f; u8 pad2[0xDC - 0x19]; } E;
extern E D_8007EC60[];
#endif

void func_8001F1F0(s32 arg0) {
    E *p = D_8007EC60;
    s32 i;
    p += arg0 * 5;
    for (i = arg0 * 5; i < (arg0 + 1) * 5; i++) {
#ifdef TARGET_PC
        p->unk18 &= 0x7F;
#else
        p->f &= 0x7F;
#endif
        p++;
    }
}
