# SnakeMe

## 1.0.0r4 (SDL3)

* **Ctrl+X** quits the game.
* **Alt+Enter** switches between full screen and window.

## 1.0.0r3 (SDL3)

* **Alt+Enter** switches between full screen and window.

## 1.0.0 Release 2 (SDL3)

* This version uses SDL 3 instead of SDL 2. The DLLs it needs are in the release zip; the
  kLIBC runtime (`libcn0`, `libgcc1`) must be installed. Where this file still says SDL2
  below, it describes the earlier release.
* SDL3 for OS/2 is still an alpha port. Building needs the SDL3 tree in `LIBs/LIB-SDL3`
  next to this repository (see the makefile, `SDL3DIR`).
* Tried only in an ArcaOS virtual machine.


Source code of my vintage snake game, back from year 2000!
I have corrected it so that it compiles without warnings with modern compilers and works on 64 bit platforms.
Yet, the C++ dialect is antique and the whole thing very dirty.
It is on github for the preservation of our common digital legacy.

[Stéphane Magnenat](http://stephane.magnenat.net)

![Snakeme ScreenShot](/doc/Snakeme.png)

Copyright 2000 Cécile Grivaz, Stéphane Magnenat, Lynda Metref, Gabriel Walt.
All rights reserved.


## Notes

All source code and original graphics are included.
More graphics and levels can be downloaded at
[stephane.magnenat.net/archives/snakeme/download.html](http://stephane.magnenat.net/archives/snakeme/download.html)

Full game extension documentation is available at:
[stephane.magnenat.net/archives/snakeme/developers.html](http://stephane.magnenat.net/archives/snakeme/developers.html)

Source tree explanation:

```
makeprev/       Preview maker tool for generating miniatures for the web site
SGU/            SnakeMe Graphics Utilities, support library under LGPL v.2
src/            Main SnakeMe source
snakeme/        SnakeMe ready-to-use working distribution,
                just need a working executable to have the full game
tools/          Sprite editor binary for Windows
BUG.txt         List of known bugs
CHANGELOG.txt   The name is clear
INSTALL.txt     Detailed install instructions
README.md       This file
CMakeLists.txt  CMake build file
SoundDOC.txt    Documentation of sound effects with filename mapping
LICENSE.txt     The GNU General Public License v.2 which applies
                to the SnakeMe's source code, graphics and sounds.
```

If you want to compile SnakeMe, go on reading INSTALL.txt

## ArcaOS / OS/2 Port

An ArcaOS/OS2 port using SDL2 is included. See [`snakeme_os2.txt`](snakeme_os2.txt) for build
instructions and runtime notes specific to that platform.

## Links
* https://stephane.magnenat.net/archives/snakeme/index.html
* https://github.com/OS2World/GAME-SDL-PUZZLE-Snakeme
