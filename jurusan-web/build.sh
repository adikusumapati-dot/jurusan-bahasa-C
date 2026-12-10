#!/bin/sh
# Compile ulang kode C ke WebAssembly (OPSIONAL, file public/jurusan.wasm sudah disertakan).
# Butuh LLVM clang dengan target wasm32 dan wasm-ld.
clang --target=wasm32 -nostdlib -O2 -Wall -Wl,--no-entry -o public/jurusan.wasm src/jurusan.c
echo "Selesai: public/jurusan.wasm"
