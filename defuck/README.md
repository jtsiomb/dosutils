Defuck - restore VGA text mode after accidents
==============================================
Sometimes you run a graphics program, it crashes, and leaves the display in a
weird mode with unreadable text, or maybe it just looks like it hang the PC and
you're still looking at the last graphics it managed to display. Type `defuck`
blindly, hit enter, and return to sanity.

Build
-----
If you already have watcom installed, run `wmake`. Otherwise just run the
assembler manually: `nasm -o defuck.com -fbin defuck.asm`.

License
-------
Author: John Tsiombikas <nuclear@mutantstargoat.com>
This program is placed in the public domain.
