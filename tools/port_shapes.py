"""The words tools/port_tables.py describes the game's address tables with, for tools/port_data.py. Adapted from the
shapes in tools/port_data.py of the WCW/nWo Revenge decompilation (its port-groundwork branch).

A shape says what lies at an address of the ROM's data. It holds sizes and counts, never a value:
    1, 2, 4, 8       a value of that many bytes, big-endian in the ROM
    [a, b, ...]      a record; its fields lie where a C compiler puts them, on the N64 and on the PC
    Arr(n, x)        n times the shape x; n may also be AUTO or ZERO
    P(x)             an address of x: 4 bytes on the N64, a pointer on the PC
    H(x)             an address of x in a record that keeps the N64's layout: on the PC a 4-byte handle (port.h)
    N(x)             a number or an address of x: a pointer-wide integer on the PC
    F                the address of a function
    GFX              a display list: N64 commands, up to and with the one that ends it
    Arr(n, GFX)      a list of exactly n commands that no command ends (one the code calls a part of)
    VTX(n)           n vertices
    RAW(bytes)       data that stays in the N64's byte order on the PC: a palette, a texture, or data that the code
                     reads with READ_BE16 (port.h). RAW(AUTO): up to the next object
    ANY              only behind P, H and N: whatever object the address lies in, which needs no description here
"""
from __future__ import annotations

AUTO = "AUTO"        # as many as fit before the next object; addresses also end at the first word that is none
ZERO = "ZERO"        # up to and with the first element whose first 4 bytes (or whole value) are 0


class Shape:
    """Two shapes are the same when they are written the same."""
    def __eq__(self, other):
        return repr(self) == repr(other)

    def __hash__(self):
        return hash(repr(self))


class Arr(Shape):
    def __init__(self, count, elem):
        self.count, self.elem = count, elem

    def __repr__(self):
        return f"Arr({self.count}, {self.elem!r})"


class Address(Shape):
    """An address field: its code in the table's layout column, and what it points to."""
    code = "p"
    pc = 8

    def __init__(self, target):
        self.target = target

    def __repr__(self):
        return f"{type(self).__name__}({self.target!r})"


class P(Address):
    pass


class H(Address):
    code, pc = "h", 4


class N(Address):
    code = "n"


class Mark(Shape):
    def __init__(self, name):
        self.name = name

    def __repr__(self):
        return self.name


class VTX(Shape):
    def __init__(self, count):
        self.count = count

    def __repr__(self):
        return f"VTX({self.count})"


class RAW(Shape):
    def __init__(self, size):
        self.size = size

    def __repr__(self):
        return f"RAW({self.size})"


F, GFX, ANY = Mark("F"), Mark("GFX"), Mark("ANY")
VERTEX = [2, 2, 2, 2, 2, 2, 1, 1, 1, 1]       # x, y, z, a flag, s, t, then four bytes of colour or normal

__all__ = ["AUTO", "ZERO", "Arr", "P", "H", "N", "F", "GFX", "VTX", "RAW", "ANY", "VERTEX"]
