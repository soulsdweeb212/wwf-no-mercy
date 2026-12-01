/* @header
 * func_8003CF2C
 * VRAM 0x8003CF2C | ROM 0x3DB2C | size 0x10
 * asm: asm/nonmatchings/main/func_8003CF2C.s
 */
/* func_8003CF2C: libultra __osPopThread(OSThread **queue) (inferred; the instructions are those of Revenge's __osPopThread).
 * Takes the first thread off a thread queue and returns it: v0 = *queue, *queue = v0->next (`next` is the thread's first
 * word, so the store goes back through a0). The thread itself is not touched: its next and queue (+8) words keep their
 * old values. There is no test for an empty queue: every queue of this game ends in the tail record D_800537C0 {next 0,
 * priority -1}. Popping that record would return it as if it were a thread and put 0 into *queue; the callers look first:
 * the four C callers and func_8003CCEC pop only if (*queue)->next is not 0 (func_800376E0 has just put a thread on the
 * queue), and func_8003CF44 pops the run queue D_800537C8, where the thread of func_800004D0 always waits: it lowers itself
 * to priority 0 and then loops without ever blocking (the idle thread).
 * Registers: a0 in (kept), v0 out, only t9 lost; a leaf without a frame. The exception handler and func_8003CCEC rely on
 * this: nothing but v0, t6..t9 and at changes in this routine and func_8003CEE4. The second lw uses the first one's result at
 * once; the VR4300 interlocks, so there is no nop.
 * Callers (jal words of the whole ROM; no j and no address word): func_80036B90 (osJamMesg), func_80036CD0 (osRecvMesg),
 * func_80036E00 (osSendMesg), func_800376E0 (osStartThread), func_8003CCEC (post an event) and func_8003CF44 (dispatch);
 * names in brackets inferred from Revenge's twins.
 * Pure logic. The C below also gives these 16 bytes when the temporary is pinned to t9 (`register ... asm("$25")`; checked
 * with the build's own comparison); plain C takes v1 for it. The asm block is kept because the original is one piece with the hand-written
 * routines around it (libultra's exceptasm.s). */
#ifdef NON_MATCHING
#include "common.h"

/* The head of a thread queue and the threads on it share the first word: `next`. */
typedef struct OSThread {
    struct OSThread *next;
} OSThread;

/* Unlinks and returns the first thread of the queue (never empty, see above). The register variable only names the
 * register the original uses for the temporary. */
OSThread *func_8003CF2C(OSThread **queue) {
    register OSThread *head = *queue;
    register OSThread *next asm("$25") = head->next;

    *queue = next;
    return head;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003CF2C\n"
    ".ent func_8003CF2C\n"
    "func_8003CF2C:\n"
    "lw $v0, 0x0($a0)\n"
    "lw $t9, 0x0($v0)\n"
    "jr $ra\n"
    "sw $t9, 0x0($a0)\n"
    ".end func_8003CF2C\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
