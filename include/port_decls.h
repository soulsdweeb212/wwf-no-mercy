/* port_decls.h: the PC declarations of the game's functions and variables, PC only (Final Mutiny).
 * Adapted from include/port_decls.h of the WCW/nWo Revenge decompilation (its port-groundwork branch).
 *
 * Game files declare what they call themselves, and many declare the same function with other types: an int where
 * the function takes a pointer, an old-style "()" declaration, an int where it returns a pointer. On the N64 that
 * works, and the matched code depends on those exact declarations, so they stay. On a 64-bit PC such a call can go
 * wrong: a pointer is 8 bytes there, and floats travel in registers of their own. So this file gives the PC one
 * declaration per function or variable, with the types of its definition, and the game files keep their own
 * declarations for the N64 only (#ifndef TARGET_PC).
 *
 * common.h includes this file as its last line on PC only, after port.h, whose renames apply here too. Nothing here
 * reaches the N64 build. */
#ifndef PORT_DECLS_H
#define PORT_DECLS_H

/* sqrtf (src/main/sqrtf.c; port.h renames it n64_sqrtf). common.h declares it static for the N64 only, so that the
 * game's calls stay real calls there. */
f32 sqrtf(f32);

/* The ROM loader (src/main): func_8000062C reads ROM, func_800007D4 and func_8000093C allocate and free heap blocks,
 * func_80003AB0 builds the resource tables, func_80003BD0 looks a resource up, func_80003C94 loads one and
 * func_80003D64 unpacks one (LZSS). Their ROM addresses are RomAddr and their descriptor a ResDesc (port.h). */
void func_8000062C(RomAddr src, void *dst, s32 size);
void *func_800007D4(u32 bytes);
void func_8000093C(void *block);
void func_80003AB0(void);
void func_80003BD0(void *out, u16 id);
ResDesc func_80003C94(u16 id, void *dst);
void func_80003D64(int *src, u8 *dst);

/* The loader's tables, which func_80003AB0 allocates and fills: D_80062C10 is the resource table as the ROM has it,
 * big-endian, and D_80062C14 each resource's size once loaded. D_800A945C counts the heap blocks in use. */
extern u32 *D_80062C10;
extern u32 *D_80062C14;
extern s32 D_800A945C;

/* Model parts (port.h's ModelPart) and their pools (ModelPool), src/main. A record parameter is void *: each file
 * reads the record through a view of its own, which follows port.h's layout ("PC definition": the file's PC version
 * of the definition takes void * where its N64 one takes its view). */
void func_8000BEB0(void *part, u8 *mesh);                            /* triangle list; PC definition */
void func_8000C1A8(void *vertices, void *mesh);                      /* vertices; PC definition */
void func_8000C314(void *part, s16 vertices, s16 triangles, s16 materialCommands); /* heap block; PC definition */
void func_8000C398(void *part, u16 id);                              /* loads a mesh; PC definition */
void func_8000C674(u16 *pixels, u16 pixelCount);                     /* a palette's grey levels */
void func_8000C8CC(void *part, s16 texture, s16 palette);            /* loads a texture; PC definition */
void func_8000CA18(void *part, s16 texture, s16 palette);            /* texture and material list */
Gfx *func_8000E784(void *part, s16 mode);                            /* textured material list; PC definition */
void func_8000F278(void *part);                                      /* untextured material list; PC definition */
void *func_80010980(void *pool, s32 count);                          /* vertices from a pool; PC definition */
Gfx *func_800109E8(void *pool, s32 count);                           /* commands from a pool; PC definition */
/* func_8000C674's weights for green and blue, and the factor that turns the sum of red, green and blue into a grey
 * level: N64 .rodata, which the files declare const. */
extern f64 D_80055B30;
extern f64 D_80055B40;
extern f64 D_80055B48;
/* The grey mode: when it is 1, func_8000C8CC turns each palette it loads grey (func_8000C674). */
extern u16 D_80047EB0;
/* func_8000F278 and func_8000E784 pick their colour combiner and render settings by it; what it stands for is not known
 * yet. */
extern u16 D_80047EB2;
/* The buffer func_8000C398 loads each mesh into, 0x600 bytes on N64 (from 0x800698F0 to the next symbol, D_80069EF0).
 * The N64 code names its bytes 1 to 3 as symbols of their own. */
extern u8 D_800698F0[0x600];

/* Effect sprites (src/main): their pairs of buffers are port.h's SpritePair. */
void func_8000F944(void *pair, s16 texture, s16 palette);            /* loads a texture and palette; PC definition */
void func_8001072C(void *vertex, s16 x, s16 y, s16 s, u16 t, u8 r, u8 g, u8 b, u8 a); /* fills one vertex */
void func_80010800(u16 *palette, s32 mode);                          /* a 16-entry palette's grey levels */
Gfx *func_80023250(void *pair, Gfx *out, u16 lod);                   /* material list; PC definition */

/* Pictures (src/ovl1): a picture drawn in tiles, and one tile's texture load. D_80103260 is overlay 1's 1.0, by which
 * func_800DACD8_ovl1 scales the height it draws a picture at. */
extern f64 D_80103260;
void func_800DACD8_ovl1(Gfx **gfxp, void *tex, s32 fmt, s32 x, s32 y, s32 texw, s32 h, s32 w, s32 dh);
void func_800E1448_ovl1(Gfx **out, void *texture, s32 format, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt);

#endif /* PORT_DECLS_H */
