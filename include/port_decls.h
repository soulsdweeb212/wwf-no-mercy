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

#endif /* PORT_DECLS_H */
