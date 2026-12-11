#include "common.h"

#ifdef TARGET_PC
/* PC: the record is a sprite's pair of buffers (port.h's SpritePair), two pointers. port_decls.h declares the
 * functions this file calls; func_80003BD0 fills a descriptor (port.h's ResDesc), which T views. */
typedef struct { void *p0; void *p4; } S8C;
_Static_assert(sizeof(S8C) == sizeof(SpritePair) && offsetof(S8C, p0) == offsetof(SpritePair, tex) &&
                   offsetof(S8C, p4) == offsetof(SpritePair, pal),
               "S8C must follow SpritePair");
typedef struct { s32 a, b, size, d; } T;
_Static_assert(sizeof(T) == sizeof(ResDesc) && offsetof(T, size) == offsetof(ResDesc, size), "T must follow ResDesc");
#else
typedef struct { s32 p0; s32 p4; } S8C;
typedef struct { s32 a, b, size, d; } T;
s32 func_800007D4(s32);
void func_8000093C(s32);
void func_80003BD0(T *, s32);
void func_80003C94(T *, s32, s32);
#endif

#ifdef TARGET_PC
void func_8000F944(void *pair, s16 arg1, s16 arg2) {
    S8C *arg0 = pair; /* PC: port_decls.h declares the record void * */
    T t1, t2; /* PC: the loader returns its descriptor (port.h), which nothing here reads */
#else
void func_8000F944(S8C *arg0, s16 arg1, s16 arg2) {
    T t1, t2, t3;
#endif

    if (arg1 != 0) {
        func_80003BD0(&t1, (u16)arg1);
        if (arg0->p0 != 0) {
            if (t1.size > 0x808) {
                func_8000093C(arg0->p0);
                arg0->p0 = 0;
                if (t1.size < 0x808) {
                    t1.size = 0x808;
                }
                arg0->p0 = func_800007D4(t1.size);
            }
        } else {
            if (t1.size < 0x808) {
                t1.size = 0x808;
            }
            arg0->p0 = func_800007D4(t1.size);
        }
#ifdef TARGET_PC
        func_80003C94((u16)arg1, arg0->p0);
#else
        func_80003C94(&t3, (u16)arg1, arg0->p0);
#endif
    }
    if (arg2 != 0) {
        func_80003BD0(&t2, (u16)arg2);
        if (arg0->p4 != 0) {
            if (t2.size > 0x20) {
                func_8000093C(arg0->p4);
                arg0->p4 = 0;
                if (t2.size < 0x20) {
                    t2.size = 0x20;
                }
                arg0->p4 = func_800007D4(t2.size);
            }
        } else {
            if (t2.size < 0x20) {
                t2.size = 0x20;
            }
            arg0->p4 = func_800007D4(t2.size);
        }
#ifdef TARGET_PC
        func_80003C94((u16)arg2, arg0->p4);
#else
        func_80003C94(&t3, (u16)arg2, arg0->p4);
#endif
    }
}
