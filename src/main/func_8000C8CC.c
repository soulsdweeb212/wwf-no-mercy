#include "common.h"

#ifdef TARGET_PC
/* PC: the record is a model part (port.h's ModelPart), whose texture (p20) and palette (p24) are pointers, at its tex
 * and pal fields. port_decls.h declares the functions this file calls; func_80003BD0 fills a descriptor (port.h's
 * ResDesc), which T views. */
typedef struct {
    u8 pad0[offsetof(ModelPart, texSize)];
    s32 c;
    u8 pad1[offsetof(ModelPart, tex) - offsetof(ModelPart, texSize) - 4];
    void *p20;
    void *p24;
} S8C;
_Static_assert(offsetof(S8C, c) == offsetof(ModelPart, texSize) && offsetof(S8C, p20) == offsetof(ModelPart, tex) &&
                   offsetof(S8C, p24) == offsetof(ModelPart, pal),
               "S8C must follow ModelPart");
typedef struct { s32 a, b, size, d; } T;
_Static_assert(sizeof(T) == sizeof(ResDesc) && offsetof(T, size) == offsetof(ResDesc, size), "T must follow ResDesc");
#else
typedef struct { s32 pad0[3]; s32 c; s32 pad1[4]; s32 p20; s32 p24; } S8C;
typedef struct { s32 a, b, size, d; } T;
s32 func_800007D4(s32);
void func_8000093C(s32);
void func_80003BD0(T *, s32);
void func_80003C94(T *, s32, s32);
void func_8000C674(s32, s32);
#endif
extern u16 D_80047EB0; /* the grey mode: when it is 1, palettes are turned grey (here) and effect sprites drawn grey (func_8002365C) */

/* func_8000C8CC: loads the texture arg1 and the palette arg2 (resource ids; 0 leaves that one as it is) of the model
 * part arg0 (func_8000C398.c). Suggested name: loadPartTexture(part, texId, palId).
 * The texture goes into a heap block at +0x20, at least 0x808 bytes, whose size +0x0C keeps; a larger texture gets a
 * new block. The palette goes into a block at +0x24 of at least 0x20 bytes (16 RGBA16 entries); a palette larger
 * than 0x20 bytes gets a new block every time, because its size is not kept. In the grey mode (D_80047EB0 is 1) the
 * palette is turned grey (func_8000C674, size / 2 entries). Sizes are the unpacked sizes (func_80003BD0's c); the
 * loads are func_80003C94's. Only caller: func_8000CA18. func_8000F944 is the same without +0x0C and the grey mode,
 * for a bare pair of texture and palette. */
#ifdef TARGET_PC
void func_8000C8CC(void *part, s16 arg1, s16 arg2) {
    S8C *arg0 = part; /* PC: port_decls.h declares the record void * */
    T t1, t2; /* PC: the loader returns its descriptor (port.h), which nothing here reads */
#else
void func_8000C8CC(S8C *arg0, s16 arg1, s16 arg2) {
    T t1, t2, t3;
#endif

    if (arg1 != 0) {
        func_80003BD0(&t1, (u16)arg1);
        if (arg0->p20 != 0) {
            if (t1.size > arg0->c) {
                func_8000093C(arg0->p20);
                arg0->p20 = 0;
                if (t1.size < 0x808) {
                    t1.size = 0x808;
                }
                arg0->p20 = func_800007D4(t1.size);
                arg0->c = t1.size;
            }
        } else {
            if (t1.size < 0x808) {
                t1.size = 0x808;
            }
            arg0->p20 = func_800007D4(t1.size);
            arg0->c = t1.size;
        }
#ifdef TARGET_PC
        func_80003C94((u16)arg1, arg0->p20);
#else
        func_80003C94(&t3, (u16)arg1, arg0->p20);
#endif
    }
    if (arg2 != 0) {
        func_80003BD0(&t2, (u16)arg2);
        if (arg0->p24 != 0) {
            if (t2.size > 0x20) {
                func_8000093C(arg0->p24);
                arg0->p24 = 0;
                if (t2.size < 0x20) {
                    t2.size = 0x20;
                }
                arg0->p24 = func_800007D4(t2.size);
            }
        } else {
            if (t2.size < 0x20) {
                t2.size = 0x20;
            }
            arg0->p24 = func_800007D4(t2.size);
        }
#ifdef TARGET_PC
        func_80003C94((u16)arg2, arg0->p24);
#else
        func_80003C94(&t3, (u16)arg2, arg0->p24);
#endif
        if (D_80047EB0 == 1) {
            func_8000C674(arg0->p24, (u16)(t2.size / 2));
        }
    }
}
