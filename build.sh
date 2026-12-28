#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
git clone --single-branch --branch superintelligence https://github.com/CyberTofue/llama.cpp.git "$work/llama"
git -C "$work/llama" checkout 05b0251a47c0bfb660ed71246c789eb80cdaadfa
cmake -S "$work/llama" -B "$work/build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
 -DLLAMA_BUILD_COMMON=OFF -DLLAMA_BUILD_TESTS=OFF -DLLAMA_BUILD_TOOLS=OFF \
 -DLLAMA_BUILD_EXAMPLES=OFF -DLLAMA_BUILD_SERVER=OFF -DLLAMA_BUILD_APP=OFF \
 -DGGML_NATIVE=OFF -DGGML_AVX=OFF -DGGML_AVX2=OFF -DGGML_FMA=OFF -DGGML_F16C=OFF \
 -DGGML_BMI2=OFF -DGGML_OPENMP=OFF -DBUILD_SHARED_LIBS=OFF -DCMAKE_CXX_FLAGS_RELEASE="-O2 -DNDEBUG"
cmake --build "$work/build" --target llama -j 4
sh link.sh "$work/llama" "$work/build"
echo "Derleme dizini $work"
makepkg -sf
