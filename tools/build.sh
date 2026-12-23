#!/bin/bash
# build.sh [-f]  --  rebuild QUAKE_0.BIN from src/ (C) and asm/ (assembly) with the
# original Cygnus 2.7-96Q3 SOA-960904 toolchain running in DOSBox, then verify.
#   -f  force a full rebuild (default: only objects whose source changed)
# Every object in build/OBJLIST.TXT is built from src/NAME.C if it exists, else
# from asm/NAME.S. Game C flags: -m2 -O2 -fomit-frame-pointer.
set -u
SATURN_INC=${SATURN_TC:-/home/claude/saturn}/INCLUDE
P=$(cd "$(dirname "$0")/.." && pwd); cd "$P"
CFLAGS="-m2 -O2 -fomit-frame-pointer"
TARGET_SHA1=af4a997e94f03811ac060987b9fe1dbbeaeb2ff0
[ "${1:-}" = "-f" ] && rm -f OBJ/*.O
mkdir -p OBJ build/TMP

# ---- decide what to rebuild -------------------------------------------------
todo=(); while read -r o; do
  o=${o%$'\r'}; [ -z "$o" ] && continue
  if [ -f "src/$o.C" ]; then s="src/$o.C"; else s="asm/$o.S"; fi
  if [ ! -f "OBJ/$o.O" ] || [ "$s" -nt "OBJ/$o.O" ] || { [ -f "src/$o.C" ] && [ ! -f "build/TMP/$o.FROMC" ]; }; then todo+=("$o"); fi
done < build/OBJLIST.TXT
# an object that switched from C back to asm (C file deleted) must also rebuild
for o in $(ls OBJ 2>/dev/null | sed 's/\.O$//'); do
  if [ ! -f "src/$o.C" ] && [ -f "build/TMP/$o.FROMC" ]; then rm -f "build/TMP/$o.FROMC" "OBJ/$o.O"; todo+=("$o"); fi
done
echo "objects to build: ${#todo[@]}"

# ---- batch the DOS commands (DOSBox runs out of tables after ~100 launches) --
rm -f build/B??.BAT
cmds=(); for o in "${todo[@]}"; do
  rm -f "OBJ/$o.O"
  if [ -f "src/$o.C" ]; then
    cmds+=("C:\\BIN\\CPP.EXE -D__sh__ -D__sh2__ -Acpu(sh) -Amachine(sh) -IC:\\INCLUDE -ISRC SRC\\$o.C BUILD\\TMP\\$o.I")
    cmds+=("C:\\BIN\\CC1.EXE BUILD\\TMP\\$o.I -quiet $CFLAGS -o BUILD\\TMP\\$o.S")
    cmds+=("C:\\BIN\\AS.EXE BUILD\\TMP\\$o.S -o OBJ\\$o.O")
    touch "build/TMP/$o.FROMC"
  else
    cmds+=("C:\\BIN\\AS.EXE ASM\\$o.S -o OBJ\\$o.O")
  fi
done
n=0; b=0; for ((i=0; i<${#cmds[@]}; i+=75)); do
  printf '@echo off\r\n' > "build/B$(printf %02d $b).BAT"
  for c in "${cmds[@]:i:75}"; do printf '%s\r\n' "$c" >> "build/B$(printf %02d $b).BAT"; done
  b=$((b+1))
done
for f in build/B??.BAT; do [ -e "$f" ] || continue
  tools/dosrun.sh "CALL BUILD\\$(basename $f)" 300 || echo "DOSBox session $f failed"
done

# ---- report failures -----------------------------------------------------------
fail=0; for o in "${todo[@]}"; do
  if [ ! -f "OBJ/$o.O" ]; then
    fail=$((fail+1))
    if [ -f "src/$o.C" ]; then
      echo "FAILED: src/$o.C   (approximate diagnostics from host gcc:)"
      gcc -fsyntax-only -w -std=gnu89 -I"$SATURN_INC" -Isrc -x c "src/$o.C" 2>&1 | head -10
    else echo "FAILED: asm/$o.S"; fi
  fi
done 2>/dev/null
[ $fail -gt 0 ] && { echo "$fail object(s) failed; not linking."; exit 1; }

# ---- C objects must be exactly the size of the region they replace ------------
python3 -I tools/checksize.py || exit 1

# ---- link + verify ---------------------------------------------------------------
rm -f build/QUAKE.OUT build/QUAKE.BIN
printf '@echo off\r\nC:\\BIN\\LD.EXE -T BUILD\\QUAKE.LD -o BUILD\\QUAKE.OUT\r\nC:\\BIN\\OBJCOPY.EXE -O binary BUILD\\QUAKE.OUT BUILD\\QUAKE.BIN\r\n' > build/LINK.BAT
tools/dosrun.sh "CALL BUILD\\LINK.BAT" 300
[ -f build/QUAKE.BIN ] || { echo "LINK FAILED (undefined symbol? check names against asm/)"; exit 1; }
sha=$(sha1sum build/QUAKE.BIN | cut -d' ' -f1)
python3 -I tools/progress.py
if [ "$sha" = "$TARGET_SHA1" ]; then echo "OK: build/QUAKE.BIN matches QUAKE_0.BIN ($sha)"; else
  echo "MISMATCH: $sha (want $TARGET_SHA1)"; python3 -I -c "
a=open('build/QUAKE.BIN','rb').read(); b=open('QUAKE_0.BIN','rb').read()
d=[i for i in range(min(len(a),len(b))) if a[i]!=b[i]]
print(f'  {len(d)} differing bytes; first at 0x{0x06007000+d[0]:08x}' if d else f'  size differs: {len(a)} vs {len(b)}')"; exit 1; fi
