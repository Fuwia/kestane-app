#!/bin/sh
set -eu
src=$1
build=$2
g++ -std=c++17 -O2 -I"$src/include" -I"$src/ggml/include" engine.cpp -o kestane-core \
    -Wl,--start-group "$build/src/libllama.a" "$build/ggml/src/"libggml*.a -Wl,--end-group -lpthread -ldl
strip kestane-core
