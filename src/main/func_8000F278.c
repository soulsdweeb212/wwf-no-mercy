#include "common.h"

#ifdef TARGET_PC
/* PC: a command is port.h's 16-byte Gfx, and the record is a model part (port.h's ModelPart): f14 is its vertices, dl
 * its material list and f1C its triangle list, all pointers. */
typedef struct
{
  s8 p0;
  s8 p1;
  s8 a;
  s8 b;
  u8 pad[offsetof(ModelPart, vtx) - 4];
  void *f14;
  Gfx *dl;
  Gfx *f1C;
} Obj;
_Static_assert(offsetof(Obj, a) == offsetof(ModelPart, vtxCount) && offsetof(Obj, b) == offsetof(ModelPart, firstVtx) &&
                   offsetof(Obj, f14) == offsetof(ModelPart, vtx) && offsetof(Obj, dl) == offsetof(ModelPart, dl) &&
                   offsetof(Obj, f1C) == offsetof(ModelPart, tri),
               "Obj must follow ModelPart");
#else
typedef struct 
{
  u32 w0;
  u32 w1;
} Gfx;
typedef struct 
{
  s8 p0;
  s8 p1;
  s8 a;
  s8 b;
  u8 pad[0x10];
  s32 f14;
  Gfx *dl;
  u32 f1C;
} Obj;
#endif
extern u16 D_80047EB2; /* picks the combiner and render settings of model parts here and in func_8000E784; what it stands for is not known */
#ifdef TARGET_PC
/* PC: a word holds the 32-bit value the N64 writes (-0x604 is 0xFFFFF9FC, not a 64-bit number), and an address goes
 * into its word whole, through port.h's DL_ADDR. */
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define GFX_ADDR(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
void func_8000F278(void *part)
{
  Obj *o = part; /* PC: port_decls.h declares the record void * */
#else
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
/* func_8000F278: writes the material list of an untextured model part (func_8000C398.c), at its +0x18. Suggested
 * name: writeUntexturedMaterialList(part).
 * When the part has vertices and fewer than 9 of them, a G_CULLDL over its vertices (from +0x03 on, +0x02 of them);
 * the render mode; one of two colour combiners, by D_80047EB2; then a branch to the triangle list (+0x1C), or the end
 * of the list when there is none.
 * The colour comes from the vertices (SHADE). D_80047EB2, which the note on its declaration calls unknown, is the tint
 * mode: func_8000E6D0 sets it to 1 together with tint colour 0, func_8000E70C sets it back to 0 and resets the tints
 * (func_80001A78). With 0 the list uses one cycle; with 1 two cycles, the second (ENVIRONMENT - COMBINED) * PRIMITIVE
 * + COMBINED, so that the primitive and environment colours tint the part (func_800018E0). Only caller:
 * func_8000C398. Nothing is returned. */
void func_8000F278(Obj *o)
{
#endif
  Gfx *g = o->dl;
  if ((o->f14 != 0) && (o->a < 9))
  {
    GFX(g++, ((o->b * 2) & 0xFFFF) | 0x03000000, ((o->b + o->a) * 2) & 0xFFFF);
  }
  GFX(g++, 0xE200001C, 0x0F0A4000);
  if (D_80047EB2 == 0)
  {
    GFX(g++, 0xFC45FE8B, -0x604);
    GFX(g++, 0xE3000A01, 0);
  }
  else
  {
    GFX(g++, 0xFC45FEA3, 0xF00FF83F);
    GFX(g++, 0xE3000A01, 0x100000);
  }
  if (o->f1C != 0)
  {
#ifdef TARGET_PC
    GFX_ADDR(g++, 0xDE010000, o->f1C);
#else
    GFX(g++, 0xDE010000, o->f1C - 0x80000000);
#endif
  }
  else
  {
    GFX(g++, 0xDF000000, 0);
  }
}
