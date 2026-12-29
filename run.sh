#!/usr/bin/env  bash
set -e

gcc -Wall -Wextra -Wno-unused-function simulation.c gameboard.c user.c -o life.exe
./life.exe