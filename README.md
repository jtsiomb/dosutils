Nuclear's DOS utilities
=======================
A collection of small utilities, which I wanted to have while using DOS, and
decided to write them. Most of these are UNIX tools, missing from MS-DOS. There
are probably other versions of some of these utilities online, but for whatever
reason I preferred to write my own.

 - `which`: locate executable in PATH.
 - `runtime`: time the execution of any program (see UNIX `time`).
 - `defuck`: return to text mode if a program died, leaving the display in a
   fucked up state.

Honorable mentions of other utilities I've written which would belong here, but
have been released as standalone projects:

 - `capsmap`: TSR for remapping caps lock: https://github.com/jtsiomb/capsmap


License
-------
Unless otherwise specified, programs in this collection are released under the
GNU GPLv3 or later.

Copyright (C) 2010-2026  John Tsiombikas <nuclear@mutantstargoat.com>

These programs are free software, feel free to use, modify, and/or redistribute
them under the terms of the GNU General Public License v3, or at your option any
later version published by the Free Software Foundation. See COPYING for
details.


Build
-----
You need some version of the Watcom C compiler and/or the NASM assembler to
build these programs. In general change into the directory of any utility you
want to build and type `wmake`. Make sure to read the `README.md` file of each
utility for further details if there is one.
