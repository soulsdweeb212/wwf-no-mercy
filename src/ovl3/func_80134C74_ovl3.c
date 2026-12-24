#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150520 and 0x80150680 for variables of its own; overlay 3's are D_80150520_ovl3 and
 * D_80150680_ovl3. */
#define D_80150520 D_80150520_ovl3
#define D_80150680 D_80150680_ovl3
#endif

typedef struct {
    u8 pad0[0x114];
} E80097FE0;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[50];
} Game;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

typedef struct {
    u8 pad0[0x18];
    u8 unk18[0x65];
} S800A98C8;

typedef struct {
    s32 unk0;
    s16 unk4[4];
} S8009ED0C;

typedef struct {
    s32 unk0;
    u8 unk4[4];
} S8009ED20;

#ifdef TARGET_PC
/* PC: the rows of D_80150520 and D_80150680 are port_decls.h's SurvivalRow. */
typedef SurvivalRow Row;
#else
typedef struct {
    u16 id;
    u16 costume;
    u16 flags;
} Row;
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u8 unk6;
    s8 unk7;
} Rank;

void bzero(void *, s32);
s32 func_80036110(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 and func_8000BAD8 */
u8 func_800D9AB0_ovl1(s32, s16, s16);
void func_8000BAD8(s32, s32, E80097FE0 *);
#endif
extern E80097FE0 D_80097FE0[];
extern Game D_800A9478;
extern S800A5FB8 D_800A5FB8;
extern S800A98C8 D_800A98C8;
extern S8009ED0C D_8009ED0C;
extern S8009ED20 D_8009ED20;
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern s32 D_800457AC;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150520_ovl3 and D_80150680_ovl3 */
extern Row D_80150520[];
extern Row D_80150680[];
#endif
extern Rank D_80150780[];

/* func_80134C74_ovl3 - name: orderSurvivalEntrants()
 *
 * The order of the 101 wrestlers of the survival match: the first wrestler from slot 0, then two lists
 * (D_80150520, D_80150680) shuffled, each row taken by its flags; then the hidden ones of
 * D_80150780 put in at 20, 30, ... 100 when not yet open; then each wrestler's record (func_8000BAD8) and level
 * (D_800A98C8 +0x18).
 *
 * Worth knowing:
 *   - Overlay 4 has variables of its own at 0x80150520 and 0x80150680 (inferred: the two overlays are never loaded
 *     together).
 */
void func_80134C74_ovl3(void) {
    u16 ids[58];
    u8 costumes[58];
    s32 i;
    s32 k;
    s32 n;
    s32 m;
    s32 pos;
    s32 start;
    s32 r;
    s32 c;
    u16 id;
    u8 costume;
    Row *p;
    Rank *q;

    D_8009ED20.unk4[0] = 0;
    D_8009ED20.unk4[1] = 0;
    D_8009ED20.unk4[2] = 0;
    D_8009ED20.unk4[3] = 0;
    bzero(D_80097FE0, 0x6CE4);
    for (i = 0; i < 0x65; i++) {
        D_800A98C8.unk18[i] = 0;
    }
    D_800457AC = i;
    n = 0;
    D_800BD4D0[0] = id = D_800A9478.unk128[0].unk0;
    D_800A9358[0] = costume = D_800A9478.unk128[0].unk2;
    for (k = 0; k < 2; k++) {
#ifdef TARGET_PC
        /* PC: the second list is a SurvivalList (port_decls.h): its rows, then the end mark's id and costume, which
         * lie where row 42 starts, so the loop reads the mark's id as row 42's id, as on the N64. */
        p = (k == 0) ? D_80150520 : D_80150680.rows;
#else
        p = (k == 0) ? D_80150520 : D_80150680;
#endif
        start = n + 1;
        m = 0;
        for (i = 0; i < 0x3A; p++, i++) {
            if (p->id == 0xFFFF) {
                break;
            }
            if (n >= 0x65) {
                break;
            }
            if (p->flags & 1) {
                if (func_800D9AB0_ovl1(0, p->id, 0) != 0) {
                    ids[m] = p->id;
                    c = p->costume;
                    costumes[m] = c;
                    m++;
                    n++;
                }
            } else if (id != p->id) {
                ids[m] = p->id;
                c = p->costume;
                costumes[m] = c;
                m++;
                n++;
            } else if (costume != p->costume) {
                ids[m] = p->id;
                c = p->costume;
                costumes[m] = c;
                m++;
                n++;
            } else if (p->flags & 2) {
                ids[m] = p->id;
                costumes[m] = 0;
                m++;
                n++;
            } else if (p->flags & 4) {
                ids[m] = p->id;
                costumes[m] = p->costume ^ 1;
                m++;
                n++;
            } else {
                ids[m] = p->id;
                costumes[m] = 3;
                m++;
                n++;
            }
        }
        i = n - start + 1;
        pos = start;
        while (i > 0) {
            r = func_80036110();
            r %= i;
            D_800BD4D0[pos] = ids[r];
            D_800A9358[pos] = costumes[r];
            for (; r < i; r++) {
                ids[r] = ids[r + 1];
                costumes[r] = costumes[r + 1];
            }
            i--;
            pos++;
        }
    }
    for (i = 20, q = D_80150780; i < 0x65; q++, i += 10) {
        if (q->unk0 == i && func_800D9AB0_ovl1(0, q->unk2, 0) == 0) {
            if (pos >= 0x65) {
                pos = 0x64;
            }
            for (k = pos; k > i; k--) {
                D_800BD4D0[k] = D_800BD4D0[k - 1];
                D_800A9358[k] = D_800A9358[k - 1];
                D_800A98C8.unk18[k] = D_800A98C8.unk18[k - 1];
            }
            D_800BD4D0[i] = q->unk2;
            D_800A9358[i] = q->unk4;
            D_800A98C8.unk18[i] = q->unk6;
            pos++;
        }
    }
    for (i = 0; i < 0x65; i++) {
#ifdef TARGET_PC
        /* PC: func_8000BAD8 takes the record of 0x114 bytes as bytes (port_decls.h). */
        func_8000BAD8(D_800BD4D0[i], D_800A9358[i], D_80097FE0[i].pad0);
#else
        func_8000BAD8(D_800BD4D0[i], D_800A9358[i], &D_80097FE0[i]);
#endif
        if (D_800A98C8.unk18[i] == 0) {
            if (i < 6) {
                D_800A98C8.unk18[i] = 0;
            } else if (i < 0x1E) {
                D_800A98C8.unk18[i] = 1;
            } else if (i < 0x46) {
                D_800A98C8.unk18[i] = 2;
            } else if (i < 0x60) {
                D_800A98C8.unk18[i] = 3;
            } else {
                D_800A98C8.unk18[i] = 4;
            }
        }
#ifdef TARGET_PC
        /* PC: the first four wrestlers are copied in a loop of their own after this one (below), so that the tools
         * see the index of D_800A4038 and D_800A8958 stay below 4. */
#else
        if (i < 4) {
            D_800A4038[i] = D_800BD4D0[i];
            D_800A8958[i] = D_800A9358[i];
            D_800A5FB8.unk70[i] = D_800A9478.unk128[i].unk3;
            D_8009ED0C.unk4[i] = D_800A98C8.unk18[i];
        }
#endif
    }
#ifdef TARGET_PC
    /* PC: the copies that the N64 makes under i < 4 in the loop above. The loop's later rounds change none of what they
     * read (func_8000BAD8 fills only D_80097FE0[i]; inferred from its code), so the values are the same. */
    for (i = 0; i < 4; i++) {
        D_800A4038[i] = D_800BD4D0[i];
        D_800A8958[i] = D_800A9358[i];
        D_800A5FB8.unk70[i] = D_800A9478.unk128[i].unk3;
        D_8009ED0C.unk4[i] = D_800A98C8.unk18[i];
    }
#endif
}
