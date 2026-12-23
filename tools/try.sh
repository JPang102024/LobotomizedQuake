#!/bin/bash
# src/*.C check: tools/diff.py verifies pool symbols too
# try.sh NAME [NAME...]  -- compile src/NAME.C (no link) and diff each against the original.
# Fast loop for matching; run tools/build.sh afterwards for the full SHA-1 check.
P=$(cd "$(dirname "$0")/.." && pwd); cd "$P"; mkdir -p OBJ build/TMP
CFLAGS="${CFLAGS:--m2 -O2 -fomit-frame-pointer}"
if command -v djrun >/dev/null; then            # native: tools/dosrun/djrun.c (about 10 ms a file)
  for n in "$@"; do n=$(echo $n | tr a-z A-Z); rm -f OBJ/$n.O; tools/ncc.sh src/$n.C OBJ/$n.O $CFLAGS 2>&1 | grep -v ': warning:\|: In function'; done
else                                            # DOSBox
printf '@echo off\r\n' > build/TRY.BAT
for n in "$@"; do n=$(echo $n | tr a-z A-Z); rm -f OBJ/$n.O
  printf 'C:\\BIN\\CPP.EXE -D__sh__ -D__sh2__ -Acpu(sh) -Amachine(sh) -IC:\\INCLUDE -ISRC SRC\\%s.C BUILD\\TMP\\%s.I\r\n' $n $n >> build/TRY.BAT
  printf 'C:\\BIN\\CC1.EXE BUILD\\TMP\\%s.I -quiet %s -o BUILD\\TMP\\%s.S\r\n' $n "$CFLAGS" $n >> build/TRY.BAT
  printf 'C:\\BIN\\AS.EXE BUILD\\TMP\\%s.S -o OBJ\\%s.O\r\n' $n $n >> build/TRY.BAT
done
tools/dosrun.sh "CALL BUILD\\TRY.BAT" 300
fi
for n in "$@"; do n=$(echo $n | tr a-z A-Z)
  if [ -f OBJ/$n.O ]; then touch build/TMP/$n.FROMC; python3 -I tools/diff.py $n | { [ "${VERBOSE:-0}" = 1 ] && cat || head -1; }
  else echo "FAILED $n:"; gcc -fsyntax-only -w -std=gnu89 -I/home/claude/saturn/INCLUDE -Isrc -x c src/$n.C 2>&1 | head -5; fi
done
