#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares D_8007B6E0, an array of port.h's SceneNode. */
void func_80002268(void *);
#else
s32 func_80002268(s32 *);
extern s32 D_8007B6E0;
#endif

void func_8001DA04(void) {
#ifdef TARGET_PC
    func_80002268(D_8007B6E0);
#else
    func_80002268(&D_8007B6E0);
#endif
}
