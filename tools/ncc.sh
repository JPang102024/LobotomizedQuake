#!/bin/bash
# ncc.sh FILE.C OUT.O [cflags]  --  compile one C file with the original CPP, CC1 and AS run by tools/dosrun/djrun
S=${SATURN_TC:-/home/claude/saturn}; P=$(cd "$(dirname "$0")/.." && pwd); T=$(mktemp -d /tmp/nccXXXXXX); trap 'rm -rf $T' EXIT
in=$(realpath "$1"); out=$(realpath -m "$2"); shift 2; cd $T; ln -s $S/INCLUDE I; ln -s $P/src S; ln -s "$in" x.C
djrun $S/BIN/CPP.EXE -D__sh__ -D__sh2__ '-Acpu(sh)' '-Amachine(sh)' -II -IS x.C x.i &&
djrun $S/BIN/CC1.EXE x.i -quiet ${*:--m2 -O2 -fomit-frame-pointer} -o x.s && djrun $S/BIN/AS.EXE x.s -o x.o && cp x.o "$out"
