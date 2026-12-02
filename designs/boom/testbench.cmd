# Fair Verilator -O3 reference build of MediumBoomV3Config BoomTile in the exact same pure C++ harness.h
verilator --cc --exe --build -j 8 -O3 -Wno-fatal --x-assign fast --x-initial fast --top-module BoomTile --prefix VBoomTile --Mdir {obj} -I{rtl} -y {rtl} -CFLAGS '-O3 -std=c++20 -march=native -I{design}' -o VBoomTile {design}/ref_main.cpp {rtl}/BoomTile.sv
