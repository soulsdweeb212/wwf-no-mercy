#include "common.h"

typedef struct N { struct N *next; } N;
extern u8 D_80069798[];
extern u8 *D_80047E90;
extern u8 *D_80047E94;
extern N *D_80047EB4;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530 */
u8 *func_8000B530(int);
#endif
void bcopy(void *, void *, int);
void func_8000B168(void);
void func_8000B1C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38, func_8000B834 and func_8000B914 */
u8 *func_8000AE38(int);
void func_8000B834(u8 *, int, u8 *);
void func_8000B914(u8 *, u8 *);
#endif

/* func_8000BBF0 - name: nameText(i)
 *
 * The address of text i of D_80069798: ten texts of 17 bytes, which func_8000B004 copies in.
 *
 * Worth knowing:
 *   - func_8010B298_ovl2 shows the result as a name (inferred: the texts are names).
 */
u8 *func_8000BBF0(int i) {
    return D_80069798 + i * 17;
}



