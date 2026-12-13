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
 * big-endian, and D_80062C14 each resource's size once loaded. D_800A945C, the count of heap blocks in use, is not
 * declared here: the same name also stands for the bytes behind the count (+0x6 to +0x14), and each file declares the
 * view it uses. The port's definition must cover them all. */
extern u32 *D_80062C10;
extern u32 *D_80062C14;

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

/* ---- Functions and variables that game files declare with other types (src/main, src/ovl4) ---- */
/* The functions that game files call through declarations of their own whose types differ from the definition's
 * (tools/port_calls.py rates those calls crash or wrong value), each declared here with the types of its definition
 * as the PC compiles it. The callers' own declarations stand behind #ifndef TARGET_PC. Where a definition's
 * parameter or result is a pointer to a struct that its own file defines under a tag, the declaration names the
 * struct by that tag, and the lines below declare the tags. A caller that passes a pointer to another struct type,
 * or an integer, gets a compiler message at the call. But a tag names one type in each file: a caller whose file
 * defines its own struct under the same tag, with whatever layout, passes it without a message (short tags such as
 * C, E and W are defined so in many files). */
struct A110; struct Bits; struct BS; struct C; struct Cfg; struct E; struct G; struct H; struct Looks; struct Man;
struct Model; struct Move; struct N; struct Obj; struct SE; struct Slot; struct Task; struct V; struct Vec3; struct W;

/* main (src/main): the game's functions. */
void func_80000590(s32 arg0, s32 arg1);
void func_800005E0(s32 arg0);
s32 *func_80000620(void);
s32 *func_80000F8C(void);
void func_80001580(s32 arg0, s32 arg1, s32 arg2);
void func_800015A4(struct Obj *obj, s16 arg1);
void *func_800016E4(void *arg0);
void func_800018E0(u8 *arg0, u8 *arg1, s32 arg2);
void func_80001918(u8 a, u8 b, u8 *c);
void func_80001A78(s32 arg0, s32 arg1);
void func_80001E08(f32 a[4][4], f32 b[4][4], f32 c[4][4]);
void func_80002DE4(s32 *arg0, Gfx *arg1, s16 arg2, s16 arg3);
s16 func_80002FA4(s32 a, s16 b, s16 c);
void func_80003050(s32 arg0);
s32 func_80003754(s32 arg0);
f32 func_800055D8(f32 x, f32 y);
void func_800063BC(struct Cfg *cfg, s32 arg1);
u8 *func_80007F94(u8 *arg0, u8 *arg1);
u8 *func_800084E0(u8 *a, s32 f);
s32 func_80008630(s32 c);
s32 func_80008720(u8 *s);
s32 func_80008824(u8 *p);
s32 func_800088D4(s32 arg0, s32 arg1);
s32 func_80008968(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_80008AEC(s32 arg0, u8 *dst, s32 x, s32 y, s32 pitch, s32 flags);
s32 func_80008D6C(s32 arg0, u8 *dst, s32 x0, s32 y0, s32 stride, s32 flags);
s32 *func_80009594(s32 arg0);
s32 func_80009654(s32 a0, s32 a1);
void func_80009DD0(s32 a0, s32 a1, s32 a2);
struct Slot *func_80009F6C(u32 arg0, u16 arg1);
void func_8000A1BC(struct Obj *obj);
u8 *func_8000A830(void);
u8 *func_8000A888(void);
u8 *func_8000A900(void);
s32 func_8000A958(s32 a, s32 b);
s32 func_8000AE38(u32 a);
void func_8000AFD4(s32 a, s32 i);
void func_8000B60C(s32 arg0, u8 *a);
void func_8000B780(s32 a0, s32 a1);
void func_8000B834(int arg0, int arg1, char *arg2);
void func_8000B914(s32 a0, s32 a1);
void func_8000BDF0(void *data);
void func_8000C4FC(struct Model *model);
void func_8000CA58(struct Model *model, s32 arg1, s32 arg2);
void func_8000CAA8(struct Obj *obj);
void func_8000D24C(struct Obj *obj, s32 arg1, s16 arg2, s16 arg3);
void func_8000D3F8(struct Obj *obj, struct Model *model);
void func_8000E098(int arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6);
void func_8000E1D8(void *gfx, f32 pitch, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ, u16 flag);
void func_8000F3B0(Gfx **dl, u32 img, char fmt, u32 siz, u32 width, s32 height, u32 stepx, u32 stepy, s32 x0, s32 y0,
                   s32 x1, s32 y1, f32 sx, f32 sy);
void func_80010FD4(void *arg0, f32 arg1);
void func_80011324(f32 arg0, f32 arg1);
s16 func_8001195C(s16 a);
s16 func_80011A54(s32 arg0);
u32 func_80011AC0(s32 arg0);
u8 func_80011AE8(s16 a);
s32 func_80011D30(s16 i);
void func_80012A8C(s32 a, s32 b);
void func_80012F48(s16 id, s16 speed, u16 flags);
void func_80013860(s16 arg0, s32 arg1);
void func_80013F48(s16 a, s32 b);
u8 func_80013FA4(s16 a);
void func_80013FD4(s32 a, s16 b, s16 c);
void func_80014494(s16 arg0, f32 arg1, f32 arg2);
void func_800154E0(s32 arg0, s32 arg1);
s32 func_800173C0(s32 a);
void func_80017780(s16 arg0, s16 arg1);
s32 func_80018510(u32 arg0, u16 arg1);
void func_80019550(s16 arg0, s8 *arg1, s16 arg2, s32 arg3);
u8 func_800196F0(u16 *arg0, s32 arg1, u16 *arg2, u16 *arg3);
void func_8001AC44(u8 *packed, struct Looks *looks);
void func_8001B220(s32 arg0);
void func_800225BC(short arg0, s16 arg1, f32 arg2);
void func_80022B98(int arg0);
void func_8002312C(s32 enable);
void func_80024F84(s16 arg0, s16 arg1, s32 arg2, struct V *arg3);
void func_800266D0(struct Bits *bits, u8 *buf, u8 size);
s32 func_800266E4(struct BS *s, u32 val, s32 n);
void func_80035040(f32 mf[4][4], f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);
void func_80038AC0(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80038B20(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4, f32 *arg5, f32 *arg6);

/* main (src/main): Nintendo SDK functions that the port replaces with its own versions
 * (docs/sdk_functions.md). The types of the decompilation's definitions, which the PC does not
 * compile; a record that the definition's file declares without a tag is void * here. */
void func_80000D38(void *arg0, struct N *arg1, s32 arg2);
s32 func_8002782C(s32 arg0);
void func_80027CA0(struct H *arg);
void func_80027D50(struct Obj *obj, s32 arg1);
void func_800343C0(void *addr, s32 len);
s32 func_80036E00(void *q, s32 msg, s32 wait);
void osInvalDCache(void *addr, s32 len);

/* overlay 4 (src/ovl4): the game's functions. */
void func_800DA630(s32 arg0, s16 arg1, s16 arg2);
void func_800DA6B4(s32 arg0, s16 arg1);
u8 func_800DC52C(void *arg0);
void func_800DCC74(s32 arg0);
void func_800E1540(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800E22D8(s16 arg0, s32 arg1);
void func_800EB6D4(struct Man *man);
void func_800EB704(s32 arg0);
void func_800EB760(struct Man *man);
void func_800EB7DC(u8 *arg0, void *arg1, u8 *arg2);
void func_800EB824(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3);
s32 func_800EBA84(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800EC698(struct W *w, s32 a, s32 b);
s32 func_800ED5AC(struct C *arg0);
s32 func_800ED844(s32 a);
s32 func_800ED8F8(s32 a);
void func_800EE1E4(u8 *arg0);
u16 func_800EE768(struct Task *arg0, s32 input);
void func_800F0D04(s32 arg0);
void func_800F0DA4(s32 arg0);
u32 func_800F0E78(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800FA920(s32 arg0);
void func_800FCEB4(s32 arg0);
f32 func_800FD5FC(s32 arg0, f32 *arg1);
int func_80110880(char *a, char *b, int c);
s32 func_80110A90(struct A110 *arg0, void *arg1);
s32 func_801117E4(struct Man *man, struct Man *other, s32 flags);
s32 func_80112074(struct SE *o, struct SE *e);
s32 func_801128C8(struct Man *arg0, struct Man *arg1, int kind);
s32 func_801161E8(s32 arg0);
u16 func_8011C1C8(struct Man *arg0, struct Man *arg1);
s32 func_8011D100(struct E *e, u32 mode);
u16 func_8011FD20(u8 *arg0, s32 arg1);
void func_80120D98(struct Man *man, s32 item, s32 kind, s32 *list);
s32 func_801227A4(struct Man *a, struct Man *b, struct Man *c, s32 mode);
s32 func_801250C4(struct Man *man, s32 anim);
s32 func_80128F5C(void *a0, void *a1, s32 a2);
void func_8012906C(u8 *a, u8 *b, s32 c);
s32 func_8012BE50(s32 arg0, s32 arg1);
void func_8012C00C(void *a0, f32 a1);
void func_8012C0A0(void *a0, f32 a1);
s32 func_8012C474(struct Man *man, struct Man *partner, f32 scale, u16 dirs, s32 skip, s32 mode);
u16 func_8012C928(struct Man *man, f32 scale, u16 dirs, s32 parts);
u16 func_8012C9B0(struct Man *man, struct Man *partner, struct Man *third, f32 scale, u16 dirs, s32 parts);
u16 func_8012CA7C(s32 *a0, s32 *a1, s32 *a2, u16 a3);
s32 func_8012E040(s32 a);
void func_8012E13C(s32 arg0, s32 arg1);
void func_8012E198(s32 arg0);
s32 func_8012E1CC(s32 arg0);
void func_8012E1E4(void);
s32 func_8012E294(s32 a, s32 b);
u16 func_8012E2D8(struct Man *a, struct Man *b);
void func_8012EA74(s32 a, s32 b);
void func_8012EA9C(s32 a, s32 b);
void func_8012EAC4(s32 arg0, f32 arg1, f32 *arg2);
void func_8012ECA0(struct Vec3 *a, struct Vec3 *b, struct Vec3 *c);
void func_8012ECD4(f32 *v);
void func_8012ED0C(f32 x, f32 y);                                    /* defined in func_8012ECD4.c */
void func_8012ED34(void);
s32 func_8012ED58(s32 a);
void func_8012EF94(void *a0, void *a1, void *a2, void *a3);
f32 func_8012F000(void *a, void *b, s32 c);
void func_8012F83C(struct Obj *obj);
void func_8012F848(struct Man *man, s32 anim, s32 blend);
void func_8012F980(s32 arg0, s32 arg1, s32 arg2);
void func_8012F9CC(u8 *arg0, s32 arg1, s32 arg2);
void func_8012FFF0(struct Man *man);
s32 func_8013061C(u8 *arg0, s32 arg1);
s32 func_80130878(struct Man *man, s32 n);
u8 func_80130898(s16 arg0, s32 arg1);
void func_80131BD0(s32 arg0, s32 arg1);
s32 func_80131DC8(s32 *arg0, s32 arg1);
s16 func_80132374(struct Task *task, struct Vec3 *target, s32 step);
void func_80132700(struct Vec3 *pos, s32 angle, struct Vec3 *out);
s32 func_80132EEC(s32 arg0);
s32 func_80132F28(s32 arg0);
s32 func_80132F90(s32 arg0);
s32 func_80132FCC(s32 arg0);
s32 func_80132FFC(struct Man *man, s32 buttons, s32 attack, s32 mode);
void func_80134420(struct Man *man, struct Man *other, s32 dirs);
s32 func_801382BC(struct Task *arg0);
s32 func_80138BE0(u8 *arg0);
void func_801399B0(struct Man *man, struct Man *other, s32 start);
void func_80139E74(u8 *arg0);
s32 func_80139F10(struct Man *man, struct Man *opp);
void func_8013CBAC(s32 n, u8 *stream, struct Looks *looks);
s32 func_8013E870(struct Man *arg0, struct Man *arg1, u16 buttons);
void func_801426CC(struct Man *arg0, struct Man *arg1);
s32 func_80142E24(u8 *a);
u8 func_801445F8(u32 a, s32 b, s32 c);

/* Variables that game files declare both as a pointer and as an integer (tools/port_calls.py
 * --externs, "pointer and integer views"). On the PC each is declared once, with the pointer
 * view; where the files have several, with one that keeps every file's arithmetic on it as it was
 * (a byte pointer where a file adds byte offsets to it). D_8014D1D8 alone has its integer view (see
 * its comment). The comment names the files' N64 views. */
extern u8 *D_80047E94;                                               /* views s32 (5), s32 * and u8 *; as D_80047E90 */
extern char *D_80047EA0; /* views s32 (5) and char *, which adds byte offsets to it */
extern u8 *D_80047EA4; /* views s32 (5), u16 * (4) and u8 *, which adds byte offsets */
extern void *D_80052354[]; /* views s32[] (3), which compare entries with 0, and void *[] */
extern void **D_80060B3C;                                            /* views s32 (4) and void ** */
extern void *D_80060BA0[];                                           /* views s32[], void *[], Ent *[] (2) and N *[] */
extern void *D_80069EF0[4];                                          /* views s32[2][4] (2), void *[4] and s16 *[4] */
extern char *D_800BD94C;                                             /* views char * and s32 */
extern s32 D_8014D1D8[]; /* views s32[] (16) and void *[]; every file passes an entry to an s32 parameter */
extern struct G *D_80151FDC[3];                                      /* views struct G *[3] (2) and s32[] */
extern void *D_80152000[0x29];                                       /* views void *[0x29], s32[] and s32 */
extern u8 *D_801520C0;                                               /* views u8 * and s32 */
extern u32 *D_80158E90;                                              /* views s32 (3) and u32 *, which steps it */
extern struct Move *D_8016B344;                                      /* views struct Move * (2) and s32 */
extern void *D_8016B57C; /* views s32 (2) and void *; one file adds a byte offset to it */

/* ---- More functions that game files declare with other types (src/main, src/ovl4) ---- */
/* As above, each with the types of its definition as the PC compiles it. A record type that only the definition's
 * file has is named there with the function's address, so no caller's own type passes for it by having the same name.
 * func_800015B4, func_8000C548, func_8000E4BC, func_8000E6C0, func_80010FC4 and func_800DB420 have PC definitions that
 * take floats, where the N64's take the floats' bits in s32 parameters. */
struct A;
struct A0_8000D284;
struct A1_8000D284;
struct A_8000C58C;
struct A_8013A738;
struct B_8000C58C;
struct E34_800105B4;
struct E34_80010688;
struct E4_80018808;
struct Ent2_8011CF9C;
struct Ent_8011D05C;
struct F_80138994;
struct G_8001AEE0;
struct G_800DB560;
struct Img;
struct Img_80009C94;
struct In_80002BB4;
struct Model_80010314;
struct O2_80010688;
struct Obj8010EEE8;
struct ObjE_800FBE54;
struct Obj_80102120;
struct Obj_80131C40;
struct P_800EC990;
struct Pair_80142CB4;
struct Place_80012130;
struct S220D0_800220D0;
struct S_8000D514;
struct S_80010C84;
struct S_800EB5E0;
struct T_80023598;
struct T_8011B168;
struct Tri;
struct V_80021B10;
struct Vec3_8012EC5C;
struct Vec3_8012EE14;
struct Vec3_8012EF14;
struct Vec3f_8012F050;
struct Vec3s_8012EC5C;
struct VecAA70_800135D0;
struct Vec_80144098;
struct Wrestler_800EC484;
void func_800015B4(struct A *arg0, s8 arg1, f32 arg2, f32 arg3, f32 arg4);
Gfx *func_80002BB4(struct In_80002BB4 *arg0, s16 arg1);
void func_80009C94(struct Img_80009C94 *img, u8 *dst, s32 arg2);
void func_8000C548(void *a0, void *a1, s8 a2, f32 a3, f32 a4, f32 a5);
void func_8000C58C(struct A_8000C58C *a, struct B_8000C58C *b, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_8000D284(struct A0_8000D284 *a0, struct A1_8000D284 *a1, int a2, int a3);
void func_8000D514(struct S_8000D514 *arg0, int arg1, int arg2);
void func_8000E4BC(void *a, f32 b, f32 c, f32 d, f32 w, f32 x, f32 y, f32 z);
void func_8000E6C0(void *obj, f32 arg1, f32 arg2, f32 arg3);
Gfx *func_80010314(struct Model_80010314 *models, s16 *arg1, u16 *arg2, s16 count);
void func_800105B4(struct E34_800105B4 *p, void *a1, s16 n);
void func_80010688(struct O2_80010688 *o, struct E34_80010688 *e, s32 a2, s16 i);
void func_80010C84(s16 arg0, struct S_80010C84 *arg1, f32 arg2);
void func_80010FC4(void *obj, f32 arg1, f32 arg2, f32 arg3);
void func_80012130(s16 man, s16 anim, s16 frame, struct Place_80012130 *pos, f32 *look, u8 flags, s32 rx, s32 rz);
u8 *func_800135D0(u8 *p, f32 *out, struct VecAA70_800135D0 *vec);
void func_80018808(u8 *arg0, struct E4_80018808 *arg1, s16 *arg2, s8 *arg3);
void func_8001AEE0(struct G_8001AEE0 *g);
void func_80021B10(struct V_80021B10 *arg0, s32 a);
void func_800220D0(struct S220D0_800220D0 *p, s16 a, s16 b, s32 c, f32 x, f32 y);
void func_80023598(struct T_80023598 *t, s32 a, s32 b, s16 c);
void func_800DB420(Gfx **arg0, struct Img *img, void *palette, f32 arg3, f32 arg4);
void func_800DB560(struct G_800DB560 **p, s32 a1, s32 a2, s32 a3, s32 a4);
void func_800EB5E0(struct S_800EB5E0 *a, s32 b);
s32 func_800EC484(struct Wrestler_800EC484 *w, s32 flag);
void func_800EC990(struct P_800EC990 *a, struct P_800EC990 *b, s32 kind);
s32 func_800FBE54(struct ObjE_800FBE54 *o);
s32 func_80102120(struct Obj_80102120 *p, s32 arg1, struct Obj_80102120 *a2, s32 a3);
void func_8010EEE8(struct Obj8010EEE8 *arg0, s32 arg1, s32 arg2);
int func_8011B168(struct T_8011B168 *t);
void func_8011CF9C(struct Ent2_8011CF9C *a, struct Ent2_8011CF9C *b, struct Ent2_8011CF9C *c);
void func_8011D05C(struct Ent_8011D05C *e, int d);
struct Vec3_8012EC5C *func_8012EC5C(struct Vec3s_8012EC5C *in, struct Vec3_8012EC5C *out);
struct Vec3_8012EE14 *func_8012EE14(struct Vec3_8012EE14 *a, struct Vec3_8012EE14 *b, struct Vec3_8012EE14 *out);
f32 func_8012EF14(struct Vec3_8012EF14 *a, struct Vec3_8012EF14 *b);
s32 func_8012F050(struct Vec3f_8012F050 *a, struct Vec3f_8012F050 *b, struct Tri *src, struct Vec3f_8012F050 *outN,
                  f32 *outD, s32 mode);
f32 func_80131C40(struct Obj_80131C40 *arg0, s32 arg1);
void func_80138994(struct F_80138994 *a);
s32 func_8013A738(struct A_8013A738 *a, struct E *p);
void func_80142CB4(s32 arg0, struct Pair_80142CB4 *arg1);
s32 func_80144098(struct Vec_80144098 *arg0, f32 arg1);

/* ---- Functions with PC definitions that take the registers their N64 versions pass on, and the functions they
 * call (src/main) ---- */
/* On the N64, func_8000B530 and func_8000B5E8 are defined to return nothing, and func_8000B5E8, func_8000AAF4,
 * func_8000AA80 and func_8000AB64 to take no parameters: the callers read the address that the last call left in
 * v0, and a function without parameters passes its caller's a0 and a1 on to the next call unchanged. On the PC
 * func_8000B530, func_8000B5E8, func_8000AAF4, func_8000AA80 and func_8000AB64 have PC
 * definitions ("PC definition") that take the parameters and return what the N64 leaves in v0. Every other file that
 * declares them with the N64 types keeps that declaration for the N64 only. */
s32 func_8000AE78(s32 a);
char *func_8000B4B8(s32 a, s32 b);
char *func_8000B560(s32 a);
u8 *func_8000B530(s32 a, s32 b);              /* returns func_8000B4B8's result; PC definition */
u8 *func_8000B5E8(s32 a);                     /* returns func_8000B560's result; PC definition */
s32 func_8000A690(s32 a, s32 b);
s32 func_8000AA80(s32 a, s32 b);              /* PC definition */
s32 func_8000AAF4(s32 a, s32 b);              /* PC definition: computes overlay 1's table, see its file */
s32 func_8000AB64(s32 a, s32 b);              /* PC definition: reads overlay 1's table from the ROM, see its file */
void func_8000BAD8(s32 arg0, s32 arg1, u8 *arg2);
/* func_8000B280 stores the address of a heap block (func_800007D4's result) in D_80047E90, and func_8000B314 frees
 * the block and sets D_80047E90 to NULL. Many files declare it as an s32; on the PC it holds a 64-bit address. */
extern u8 *D_80047E90;

#endif /* PORT_DECLS_H */
