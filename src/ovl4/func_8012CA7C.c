#include "common.h"

typedef struct {
    s16 id;
    s16 b;
    s16 c;
    s16 pad;
    f32 f;
    s32 x;
#ifdef TARGET_PC
    f32 y; /* PC: func_8012C928's second argument. The N64 loads the word and passes it in a1 as it is (lw a1); the
            * ROM's words here are floats (4.0f and 2.0f), and the PC must pass a float as one. */
#else
    s32 y;
#endif
} Ent8012CA7C;
extern Ent8012CA7C D_8014D70C[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012C9B0 */
s32 func_8012C928(s32 *, s32, s32, s32);
s32 func_8012C9B0(s32 *, s32, s32, f32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares the three records void *, because each caller has a type of its own for them. */
u16 func_8012CA7C(void *arg0, void *arg1, void *arg2, u16 a3)
{
    s32 *a0 = arg0;
    s32 *a1 = arg1;
    s32 *a2 = arg2;
    s32 i;
#else
u16 func_8012CA7C(s32 *a0, s32 *a1, s32 *a2, u16 a3)
{
    s32 i;
#endif
    for (i = 0; D_8014D70C[i].id != -1; i++) {
        if (D_8014D70C[i].id == a0[5]) {
#ifdef TARGET_PC
            /* PC: the N64 code masks each address with 0 or -1 in an s32; a pointer does not fit in one on PC. */
            if (a2 != NULL && D_8014D70C[i].c != a2[5]) {
                a2 = NULL;
            }
            if (D_8014D70C[i].b != a1[5]) {
                a1 = NULL;
            }
#else
            if (a2) {
                a2 = (s32 *)((s32)a2 & -(D_8014D70C[i].c == a2[5]));
            }
            a1 = (s32 *)((s32)a1 & -(D_8014D70C[i].b == a1[5]));
#endif
            if (a1 == 0 && a2 == 0) {
                return func_8012C928(a0, D_8014D70C[i].y, a3, D_8014D70C[i].x);
            }
#ifdef TARGET_PC
            return func_8012C9B0((struct Man *)a0, (struct Man *)a1, (struct Man *)a2, D_8014D70C[i].f, a3,
                                 D_8014D70C[i].x);
#else
            return func_8012C9B0(a0, (s32)a1, (s32)a2, D_8014D70C[i].f, a3, D_8014D70C[i].x);
#endif
        }
    }
    return 0;
}
