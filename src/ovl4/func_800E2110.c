#include "common.h"

void func_800030D8(void);
void func_8000FFE4(void *);
void func_80011EE0(void);
void func_80014678(s16);
void func_800182C0(void);
void func_8001B39C(void);
void func_80024AE4(void);
void func_80025B4C(void);
void func_800DBD10(void);
void func_800DE6EC(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EB0 */
extern s16 D_80047EB0;
#endif
extern u8 D_800A10CC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158F18 */
extern u8 D_80158F18[];
#endif
extern u16 D_8016B920[];

void func_800E2110(void) {
    u32 i;
    u16 *p;
    func_800030D8();
    for (i = 0, p = D_8016B920; i < 4; i++) {
        do {
            func_80014678(i);
            D_800A10CC[i] = 0;
        } while (0);
#ifdef TARGET_PC /* on PC, no test of the address: both branches do the same */
        p++;
#else
        if ((s32)p < 0) {
            p++;
        } else {
            p++;
        }
#endif
    }
    func_80024AE4();
    func_80025B4C();
#ifdef TARGET_PC /* on PC, D_80158F18 is one SceneNode, not an array */
    func_8000FFE4(&D_80158F18);
#else
    func_8000FFE4(D_80158F18);
#endif
    func_800182C0();
    func_8001B39C();
    func_80011EE0();
    func_800DE6EC();
    func_800DBD10();
    D_80047EB0 = 0;
}
