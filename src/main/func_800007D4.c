#include "common.h"

typedef struct Blk
{
  struct Blk *next;
  unsigned int size;
  unsigned long long magic;
} Blk;
extern void bzero(void *, int);
extern Blk *D_800435F0;
extern int D_800A945C;
extern Blk D_8016E000;
/* func_800007D4: the game's heap allocator: returns a block of at least arg0 bytes, or NULL when no free block is
 * large enough. Suggested name: heapAlloc(size).
 * - The heap is 0x221800 bytes at D_8016E000; it ends where the first frame buffer, D_8038F800, starts. It is cleared
 *   to zero on the first call (while D_800435F0 is still NULL). Its free blocks form a circular list in address
 *   order, and D_800435F0 points at the list where the last search ended.
 * - Every block starts with a 16-byte header (Blk): the next free block, the block's size in 16-byte units (header
 *   included), and a magic word: 0xBABEFACE on a free block, 0xCAFE4ABE on one in use. The magic is stored as a
 *   64-bit number, so +0x08 holds 0 and the word itself is at +0x0C.
 * - A request is rounded up to 16-byte units, plus one unit for the header. The search takes the smallest free block
 *   that fits (best fit): an exact fit leaves the list, a larger one gives the request from its end.
 * - It returns the address just after the header. The block is not cleared. D_800A945C counts the blocks in use.
 * - func_8000093C frees a block. 74 functions call this one: 32 in main and the rest in overlays 1, 3, 4 and 5. */
#ifdef TARGET_PC
/* PC: the port's heap (port_heap_alloc in port.h says why the N64's cannot run here). D_800A945C still counts the
 * blocks in use. */
void *func_800007D4(u32 arg0) {
    void *p = port_heap_alloc(arg0);

    D_800A945C++;
    return p;
}
#else
Blk *func_800007D4(unsigned int arg0)
{
  Blk *prev = D_800435F0;
  Blk *new_var;
  Blk *cur;
  Blk *best;
  Blk *bestprev;
  unsigned int need;
  unsigned int bsize;
  unsigned int s;
  if (prev == 0)
  {
    bzero(&D_8016E000, 0x221800);
    prev = &D_8016E000;
    D_8016E000.next = &D_8016E000;
    D_8016E000.size = 0x22180;
    D_800435F0 = &D_8016E000;
    D_8016E000.magic = 0xBABEFACEULL;
    D_800A945C = 0;
  }
  need = ((arg0 + 0xF) >> 4) + 1;
  best = 0;
  bsize = -1;
  for (cur = prev->next;; prev = cur, cur = cur->next)
  {
    s = cur->size;
    if (s >= need)
    {
      if (s < bsize)
      {
        best = cur;
        bestprev = prev;
        bsize = s;
      }
    }
    if (cur == D_800435F0)
    {
      prev = bestprev;
      cur = best;
      new_var = cur;
      if (cur != 0)
      {
        if (cur->size == need)
        {
          prev->next = cur->next;
          cur->next = 0;
        }
        else
        {
          new_var->size -= need;
          cur += cur->size;
          cur->size = need;
          cur->next = prev->next;
        }
        cur->magic = 0xCAFE4ABEULL;
        D_800435F0 = prev;
        D_800A945C++;
        cur++;
      }
      break;
    }
  }

  return cur;
}
#endif
