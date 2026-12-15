#include "common.h"

typedef struct V_80021B10 { s16 a, x, y, pad[5]; } V;
#ifdef TARGET_PC /* on PC, a row is ten pointers, as func_80021F38.c has it; the last four hold s16s */
typedef struct { void *p[6]; s16 v[7]; s16 pad[9]; } S;
_Static_assert(sizeof(S) == 10 * sizeof(void *), "a row of D_80084370");
#else
typedef struct { void *p[6]; s16 v[7]; s16 pad; } S;
#endif
typedef struct { f32 a, b, c; u8 pad[0x1C]; } T;
extern s8 D_80052848[];
extern s8 D_8005284C[];
extern u8 D_80052888[];
extern S D_80084370[];
#ifdef TARGET_PC
/* PC: D_80084414 is inside the object at D_80084410. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80084410[];
#define D_80084414 ((T (*)[3])(D_80084410 + 0x4))
#else
extern T D_80084414[][3];
#endif

/* func_80021B10 - name: updateRopeVertices(vertices, side)
 *
 * Moves a ring side's ropes to where they are pushed (a wrestler running into them). The ropes rest at height y 140,
 * 175 and 210 (D_80052888) and depth z 0. D_80084414[side][rope] says where along the side the rope is pushed (a)
 * and how far it moves up or down (b) and in or out (c) there; the move shrinks evenly to 0 at both corner posts
 * (x = -224 and 224).
 * Of each joint's 4 vertices per rope, the first two are 2 above and below the rope at z 0 (the standing strip), the
 * other two 2 in front of and behind it (the flat strip).
 * Last, each rope piece's work block gets the larger in/out offset of the top rope at its two joints as the z of its
 * centre (+0x14; func_80021F38 set x and y), probably its place when meshes are sorted by distance. */
#ifdef TARGET_PC
/* PC: port_decls.h declares the vertices void *, because the callers have views of their own. */
void func_80021B10(void *vertices, s32 a)
{
    V *arg0 = vertices;
#else
void func_80021B10(V *arg0, s32 a)
{
#endif
    s16 i;
    s32 j, k;
    f32 yf, d, r, x, y;
    s16 v;
    s16 n;
    u8 *p;

    i = 0;
    do {
        yf = i * 74 - 224;
        for (j = 0; j < 3; j++) {
            d = D_80084414[a][j].a;
            if (yf < d) {
                r = (yf - -224.0f) / (d - -224.0f);
            } else {
                r = (224.0f - yf) / (224.0f - d);
            }
            x = D_80084414[a][j].b * r + D_80052888[j];
            y = D_80084414[a][j].c * r;
            for (k = 0; k < 4; k++) {
                arg0->x = x + D_80052848[k];
                arg0->y = y + D_8005284C[k];
                arg0++;
            }
        }
#ifdef TARGET_PC
        D_80084370[a].v[i] = (s32)y; /* PC: y can be below 0, which C does not define for a conversion to u32 */
#else
        D_80084370[a].v[i] = (u32)y;
#endif
        i++;
    } while (i < 7);
    for (j = 0; j < 6; j++) {
        p = D_80084370[a].p[j];
        n = D_80084370[a].v[j + 1];
        v = D_80084370[a].v[j];
        if (v < n) {
            v = n;
        }
#ifdef TARGET_PC /* on PC, p is a WorkBlock, whose fields lie at other offsets */
        ((WorkBlock *)p)->unkC[2] = v;
#else
        *(f32 *)(p + 0x14) = v;
#endif
    }
}
