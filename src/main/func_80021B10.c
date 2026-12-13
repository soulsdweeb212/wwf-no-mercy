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
extern T D_80084414[][3];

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
        D_80084370[a].v[i] = (u32)y;
        i++;
    } while (i < 7);
    for (j = 0; j < 6; j++) {
        p = D_80084370[a].p[j];
        n = D_80084370[a].v[j + 1];
        v = D_80084370[a].v[j];
        if (v < n) {
            v = n;
        }
        *(f32 *)(p + 0x14) = v;
    }
}
