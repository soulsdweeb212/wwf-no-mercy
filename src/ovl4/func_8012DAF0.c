#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
extern int func_8012EC5C();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF94 */
extern void func_8012EF94();
#endif
extern int D_80097EC0;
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
extern Seg D_80147E74;
extern Seg D_8014B88C;
extern Seg D_8014C588;
extern Wall **D_8014D06C[]; /* lists of records; list 10 holds D_80147120's record first */
extern Seg **D_8014DA2C[];
extern Area *D_8014DA6C[];
#else
extern s16 D_80147120;
extern char D_80147A50[];
extern char D_80147E74[];
extern char D_8014B470[];
extern char D_8014B500[];
extern char D_8014B88C[];
extern char D_8014C078[];
extern char D_8014C108[];
extern char D_8014C138[];
extern char D_8014C1C8[];
extern char D_8014C1F8[];
extern char D_8014C288[];
extern char D_8014C588[];
extern void *D_80147C40;
extern void *D_8014B5DC;
extern void *D_8014C39C;
extern void *D_8014C3A0;
extern void *D_8014C3A4;
extern void *D_8014C3A8;
extern void *D_8014C3AC;
extern void *D_8014C3B0;
extern void *D_8014CACC;
extern void *D_8014CB94;
extern void *D_8014CBD0;
extern void *D_8014B5D8[];
extern void *D_8014B61C;
extern char **D_8014D06C[];
#endif
void func_8012DAF0(void)
{
  int i;
#ifdef TARGET_PC
  Wall **p;
#else
  char **p;
#endif
  char *cur;
  char *prev;
  char v1[16];
  char v2[16];
  char v3[16];
#ifdef TARGET_PC
  void *a; /* PC: addresses, which an int cannot hold on PC */
  void *b;
#else
  int a;
  int b;
#endif
  int f;
  for (i = 0; D_8014D06C[i] != 0; i++)
  {
    p = D_8014D06C[i];
    prev = 0;
#ifdef TARGET_PC
    cur = (char *)*p;
#else
    cur = *p;
#endif
    do
    {
      f = prev != 0;
      if (f)
      {
#ifdef TARGET_PC
        ((Wall *)prev)->next = PTR_SLOT(cur); /* PC: the field holds a handle */
#else
        *((char **) (prev + 0x2C)) = cur;
#endif
      }
      a = func_8012EC5C(cur, v1);
      b = func_8012EC5C(cur + 6, v2);
      func_8012EF94(a, b, func_8012EC5C(cur + 0xC, v3), cur + 0x18);
      prev = cur;
      p++;
#ifdef TARGET_PC
      cur = (char *)*p;
#else
      cur = *p;
#endif
    }
    while (cur != 0);
  }

  f = D_80097EC0;
#ifdef TARGET_PC
  /* PC: the N64 code below, with each field reached through its record, pair, list or area. */
  D_8014DA2C[0][1]->last = &D_801475A0[25]; /* D_80147C40 */
  D_8014DA6C[0][1].pair = &D_80147E74;      /* D_8014CACC */
  D_8014DA6C[12][0].pair = &D_8014B88C;     /* D_8014CB94 */
  D_8014B5D8.first = &D_8014B470[0];
  D_8014B5D8.last = &D_8014B470[3];
  D_8014C39C.first = &D_8014C078[8];
  D_8014C39C.last = &D_8014C078[11];
  D_8014C3A4.first = &D_8014C078[0];
  D_8014C3A4.last = &D_8014C078[3];
  D_8014C3AC.first = &D_8014C078[4];
  D_8014C3AC.last = &D_8014C078[7];
  D_8014DA6C[15][0].pair = &D_8014C588;     /* D_8014CBD0 */
  D_8014DA2C[12][1] = &D_8014B5D8;          /* D_8014B61C */
  f &= 0x100000;
  D_8014D06C[10][0]->unk28 = f ? 0x1121 : 0x200; /* D_80147120 */
#else
  D_80147C40 = D_80147A50;
  D_8014CACC = D_80147E74;
  D_8014CB94 = D_8014B88C;
  D_8014B5D8[0] = D_8014B470;
  D_8014B5DC = D_8014B500;
  D_8014C39C = D_8014C1F8;
  D_8014C3A0 = D_8014C288;
  D_8014C3A4 = D_8014C078;
  D_8014C3A8 = D_8014C108;
  D_8014C3AC = D_8014C138;
  D_8014C3B0 = D_8014C1C8;
  D_8014CBD0 = D_8014C588;
  D_8014B61C = D_8014B5D8;
  f &= 0x100000;
  D_80147120 = f ? 0x1121 : 0x200;
#endif
}
