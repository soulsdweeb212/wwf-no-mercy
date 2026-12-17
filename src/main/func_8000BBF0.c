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

u8 *func_8000BBF0(int i) {
    return D_80069798 + i * 17;
}



