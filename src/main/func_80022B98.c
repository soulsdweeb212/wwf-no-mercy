#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares D_80084000, whose records are port.h's SceneNode. */
#else
typedef struct { char pad[0x1C]; char m[0xC0]; } O;
#endif
typedef struct { s16 a; s16 b; } P;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80084000 */
extern O D_80084000[];
#endif
extern P D_800845F0[][3];
extern double D_80055E18;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(void *, int, float, float, float);
#endif
void func_80002268(void *);
void func_80010FD4(void *, float);
void func_80021F38(int, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800225BC */
void func_800225BC(int, s16, float);
#endif
void func_80038900(void *, void *, void *);
void func_80022B98(int arg0)
{
    char mtx[0x40];
    int i, j;
    int c;
    c = ((s16)arg0 < 0xB) ? arg0 : 0;
    for (i = 0; i < 4; i++) {
        func_800225BC(0xB, i, 0.0f);
        func_800015B4(&D_80084000[i], 4, 0.0f, 0.0f, 230.0f);
        func_80010FD4(mtx, i * D_80055E18);
#ifdef TARGET_PC
        func_80038900(D_80084000[i].local, mtx, D_80084000[i].local);
#else
        func_80038900(D_80084000[i].m, mtx, D_80084000[i].m);
#endif
        func_80021F38(i, c);
        func_80002268(&D_80084000[i]);
        for (j = 0; j < 3; j++) {
            D_800845F0[i][j].a = -1;
            D_800845F0[i][j].b = 0;
        }
    }
}
