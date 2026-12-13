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

/* func_8000C398: loads the mesh arg1 (a resource) into the model part arg0 and builds the part's vertices and lists
 * from it. Suggested name: loadPartMesh(part, meshId).
 *
 * Callers: func_8000C58C and func_80010314. Without a pool (+0x30 is 0) a part with vertices and triangles gets one
 * heap block for its vertices and both lists (func_8000C314); a part that lacks either goes the pool's way with a
 * pool of NULL, which gives each piece a heap block of its own (func_80010980, func_800109E8). The material list
 * written here is the untextured one (func_8000F278); func_8000E784 (called by func_8000CA18) writes a textured one
 * in the same place.
 *
 * A model part is a 0x34-byte record (S here; func_8001B548.c calls it Sprite):
 *   +0x00 s8  1 once a mesh is loaded (func_8000C4FC clears the record)
 *   +0x01 s8  the mesh's triangles (its byte 2)
 *   +0x02 s8  the mesh's vertices (its byte 1 without bit 7)
 *   +0x03 s8  the first vertex that the material list's cull command covers (func_8000F278)
 *   +0x04 s8  the high half of the mesh's byte 3; +0x05 its low half
 *   +0x06 u8  bit 7 of the mesh's byte 1; func_8000E784 picks its colour combiner by it
 *   +0x08 s16 the texture's width, 1 << its masks; +0x0A its height, 1 << its maskt (func_8000E784)
 *   +0x0C s32 the bytes allocated for the texture (func_8000C8CC)
 *   +0x10     the heap block that holds the vertices and both lists (func_8000C314)
 *   +0x14     the vertices, 16-byte RSP vertices (func_8000C1A8)
 *   +0x18     the material list (func_8000F278 or func_8000E784), which ends with a branch to the triangle list
 *   +0x1C     the triangle list (func_8000BEB0)
 *   +0x20     the texture: an 8-byte header, then the texels (func_8000C8CC)
 *   +0x24     its palette, RGBA16 entries
 *   +0x28, +0x2C  not known
 *   +0x30     the pool the vertices and lists come from (func_80010980.c), or 0: one heap block (func_8000C314)
 *
 * The mesh is read into the buffer D_800698F0 (0x600 bytes, to D_80069EF0; a larger mesh would overwrite what follows
 * it): an 8-byte header (byte 1 the vertices and bit 7, byte 2 the triangles, byte 3 two 4-bit values), then the packed
 * vertices, 8 bytes each (func_8000C1A8), then the triangles, 3 bytes each (func_8000BEB0). A material list gets 0x18
 * commands. */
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
