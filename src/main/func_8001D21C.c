#include "common.h"

#ifndef TARGET_PC /* on PC, the code uses D_80077ED0 (port_decls.h), whose entry 4 D_80078240 is */
extern char D_80078240[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007C098, D_8007C1D8, D_8007C588 and D_8007CE80 */
extern int D_8007C098[], D_8007C1D8[], D_8007C588[], D_8007CE80[];
#endif
extern unsigned int D_8007D7A0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D3F0 */
extern void func_8000D3F0();
#endif
#ifdef TARGET_PC
extern void func_80002268(void *);
#else
extern void func_80002268();
#endif

void func_8001D21C(void) {
#ifdef TARGET_PC
    SceneNode *p = &D_80077ED0[4];
#else
    char *p = D_80078240;
#endif
    if (D_8007D7A0 % 15 == 0) {
        func_8000D3F0(p, D_8007C098[(D_8007D7A0 / 15) & 1]);
    }
#ifdef TARGET_PC
    p++;
#else
    p += 0xDC;
#endif
    if (D_8007D7A0 % 12 == 0) {
        func_8000D3F0(p, D_8007C1D8[(D_8007D7A0 / 12) & 1]);
    }
#ifdef TARGET_PC
    p++;
#else
    p += 0xDC;
#endif
    if (D_8007D7A0 % 10 == 0) {
        func_8000D3F0(p, D_8007C588[(D_8007D7A0 / 10) & 1]);
    }
#ifdef TARGET_PC
    p++;
#else
    p += 0xDC;
#endif
    if ((D_8007D7A0 & 7) == 0) {
#ifdef TARGET_PC
        /* PC: the N64 code works out the entry's byte offset, 0 or 4. */
        func_8000D3F0(p, D_8007CE80[(D_8007D7A0 >> 3) & 1]);
#else
        func_8000D3F0(p, *(int *)((char *)D_8007CE80 + ((D_8007D7A0 >> 1) & 4)));
#endif
    }
#ifdef TARGET_PC
    func_80002268(p - 7);
#else
    func_80002268(p - 0x604);
#endif
}
