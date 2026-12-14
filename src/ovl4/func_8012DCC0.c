#include "common.h"

#ifdef TARGET_PC
/* PC: the linked records, 0x30 bytes each as on the N64, with a handle at 0x2C, and the pairs, lists and areas that point
 * to them, which hold pointers. The N64 code also has symbols for single fields inside them; the PC goes through the
 * record, pair, list or table that holds the field. */
typedef struct Wall {
    s16 v[4][3];
    f32 normal[3];
    s16 unk24;
    u16 unk26;
    u16 unk28;
    s16 pad2A;
    u32 next; /* handle of the next record */
} Wall;
_Static_assert(sizeof(Wall) == 0x30 && offsetof(Wall, next) == 0x2C, "a linked record keeps the N64's layout");
typedef struct Seg {
    Wall *first;
    Wall *last;
} Seg;
typedef struct Area {
    Seg *pair;
    Seg **lists[4];
} Area;
extern Wall D_801475A0[26]; /* D_80147660 is [4], D_801476C0 [6], D_80147780 [10], D_80147A50 [25] */
extern Wall D_8014B470[5];  /* D_8014B500 is [3], D_8014B530 [4] */
extern Wall D_8014C078[13]; /* D_8014C108 is [3], D_8014C138 [4], D_8014C1C8 [7], D_8014C1F8 [8], D_8014C288 [11],
                             * D_8014C2B8 [12] */
extern Seg D_8014B5D8;
extern Seg D_8014C39C;
extern Seg D_8014C3A4;
extern Seg D_8014C3AC;
extern Wall **D_8014D06C[]; /* lists of records; [5] and [6] of list 10 are the records before and at D_80147218 */
extern Seg **D_8014DA2C[];
extern Area *D_8014DA6C[];

void func_8012DCC0(s32 arg0) {
    /* PC: the N64 code below, with each field reached through its record, pair, list or area. */
    switch (arg0) {
    case 0:
        D_801475A0[2].next = PTR_SLOT(&D_801475A0[0]); /* D_8014762C */
        D_801475A0[3].next = PTR_SLOT(&D_801475A0[4]); /* D_8014765C */
        break;
    case 1:
        D_801475A0[8].next = PTR_SLOT(&D_801475A0[6]);  /* D_8014774C */
        D_801475A0[9].next = PTR_SLOT(&D_801475A0[10]); /* D_8014777C */
        D_8014DA2C[0][1]->last = &D_801475A0[10];       /* D_80147C40 */
        break;
    case 2:
        D_8014D06C[10][5]->next = PTR_SLOT(D_8014D06C[10][6]); /* D_80147214 = D_80147218 */
        D_8014DA6C[0][1].pair = NULL;                          /* D_8014CACC */
        break;
    case 3:
        D_8014B5D8.first = &D_8014B470[4];
        D_8014B5D8.last = &D_8014B470[4];
        D_8014DA6C[12][0].pair = NULL; /* D_8014CB94 */
        D_8014DA2C[12][1] = NULL;      /* D_8014B61C */
        break;
    case 4:
        D_8014C39C.first = &D_8014C078[12];
        D_8014C39C.last = &D_8014C078[12];
        D_8014DA6C[15][0].pair = NULL; /* D_8014CBD0 */
        break;
    case 5:
        D_8014C3A4.first = &D_8014C078[12];
        D_8014C3A4.last = &D_8014C078[12];
        break;
    case 6:
        D_8014C3AC.first = &D_8014C078[12];
        D_8014C3AC.last = &D_8014C078[12];
        break;
    }
}
#else
extern char D_80147218[];
extern char D_801475A0[];
extern char D_80147660[];
extern char D_801476C0[];
extern char D_80147780[];
extern char D_8014B530[];
extern char D_8014C2B8[];
extern void *D_80147214;
extern void *D_8014762C;
extern void *D_8014765C;
extern void *D_8014774C;
extern void *D_8014777C;
extern void *D_80147C40;
extern void *D_8014B5D8;
extern void *D_8014B5DC;
extern void *D_8014B61C;
extern void *D_8014C39C;
extern void *D_8014C3A0;
extern void *D_8014C3A4;
extern void *D_8014C3A8;
extern void *D_8014C3AC;
extern void *D_8014C3B0;
extern void *D_8014CACC;
extern void *D_8014CB94;
extern void *D_8014CBD0;

void func_8012DCC0(s32 arg0) {
    switch (arg0) {
    case 0:
        D_8014762C = D_801475A0;
        D_8014765C = D_80147660;
        break;
    case 1:
        D_8014774C = D_801476C0;
        D_8014777C = D_80147780;
        D_80147C40 = D_80147780;
        break;
    case 2:
        D_80147214 = D_80147218;
        D_8014CACC = NULL;
        break;
    case 3:
        D_8014B5D8 = D_8014B530;
        D_8014B5DC = D_8014B530;
        D_8014CB94 = NULL;
        D_8014B61C = NULL;
        break;
    case 4:
        D_8014C39C = D_8014C2B8;
        D_8014C3A0 = D_8014C2B8;
        D_8014CBD0 = NULL;
        break;
    case 5:
        D_8014C3A4 = D_8014C2B8;
        D_8014C3A8 = D_8014C2B8;
        break;
    case 6:
        D_8014C3AC = D_8014C2B8;
        D_8014C3B0 = D_8014C2B8;
        break;
    }
}
#endif
