#include "common.h"

#ifdef TARGET_PC
/* PC: the record is a model part (port.h's ModelPart), whose vertices (f14), material list (f18), triangle list (f1C)
 * and pool (f30) are pointers. port_decls.h declares the functions this file calls. */
typedef struct {
    s8 f0, f1, f2, f3, f4, f5; u8 f6; u8 pad7[offsetof(ModelPart, vtx) - 7];
    void *f14; Gfx *f18, *f1C; u8 pad20[offsetof(ModelPart, pool) - offsetof(ModelPart, tex)];
    void *f30;
} S;
_Static_assert(sizeof(S) == sizeof(ModelPart) && offsetof(S, f14) == offsetof(ModelPart, vtx) &&
                   offsetof(S, f18) == offsetof(ModelPart, dl) && offsetof(S, f1C) == offsetof(ModelPart, tri) &&
                   offsetof(S, f30) == offsetof(ModelPart, pool),
               "S must follow ModelPart");
/* PC: the mesh buffer is one array (port_decls.h). The N64 code names its bytes 1 to 3 as symbols of their own; on PC
 * they are its elements. */
#define D_800698F1 (D_800698F0[1])
#define D_800698F2 (D_800698F0[2])
#define D_800698F3 (D_800698F0[3])

void func_8000C398(void *part, u16 arg1) {
    S *arg0 = part; /* PC: port_decls.h declares the record void * */
    u8 *p = D_800698F0;
    int a1;
    int a2;
    ResDesc d;

    /* PC: a mesh larger than the buffer would overwrite what follows it on N64; here it stops the program. */
    func_80003BD0(&d, arg1);
    if (d.size > (s32)sizeof(D_800698F0)) {
        port_fatal("func_8000C398: mesh 0x%X is %d bytes, and its buffer holds %d", (unsigned)arg1, (int)d.size,
                   (int)sizeof(D_800698F0));
    }
    func_80003C94(arg1, p);
#else
typedef struct {
    s8 f0, f1, f2, f3, f4, f5; u8 f6; u8 pad7[0xD];
    int f14, f18, f1C; u8 pad20[0x10];
    int f30;
} S;
int func_80003C94(void *, int, void *);
void func_8000BEB0(void *, void *);
void func_8000C1A8(int, void *);
void func_8000C314(void *, int, int, int);
void func_8000F278(void *);
int func_80010980(int, int);
int func_800109E8(int, int);
extern u8 D_800698F0;
extern u8 D_800698F1;
extern u8 D_800698F2;
extern u8 D_800698F3;

void func_8000C398(S *arg0, u16 arg1) {
    char sp10[16];
    u8 *p = &D_800698F0;
    int a1;
    int a2;
    func_80003C94(sp10, arg1, p);
#endif
    arg0->f6 = D_800698F1 & 0x80;
    D_800698F1 &= 0x7F;
    arg0->f0 = 1;
    arg0->f2 = D_800698F1;
    arg0->f1 = D_800698F2;
    arg0->f4 = D_800698F3 >> 4;
    arg0->f5 = D_800698F3 & 0xF;
    if (arg0->f30 == 0) {
        a1 = arg0->f2;
        if (a1 > 0) {
            a2 = arg0->f1;
            if (a2 > 0) {
                func_8000C314(arg0, a1, a2, 0x18);
                if (arg0->f2 > 0) {
                    func_8000C1A8(arg0->f14, p);
                }
                if (arg0->f1 > 0) {
                    func_8000BEB0(arg0, p);
                    func_8000F278(arg0);
                }
                return;
            }
        }
    } else {
        a1 = arg0->f2;
    }
    if (a1 > 0) {
        arg0->f14 = func_80010980(arg0->f30, (u16)a1);
    }
    if (arg0->f1 > 0) {
        arg0->f1C = func_800109E8(arg0->f30, (u16)((arg0->f1 / 2) + 5));
        arg0->f18 = func_800109E8(arg0->f30, 0x18);
    }
    if (arg0->f2 > 0) {
        func_8000C1A8(arg0->f14, p);
    }
    if (arg0->f1 > 0) {
        func_8000BEB0(arg0, p);
        func_8000F278(arg0);
    }
}
