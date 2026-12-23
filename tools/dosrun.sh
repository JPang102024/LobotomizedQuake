#!/bin/bash
# dosrun.sh "DOS command" [timeout]  -- C: = toolchain, D: = project root, cwd D:\
TC=${SATURN_TC:-/home/claude/saturn}
P=$(cd "$(dirname "$0")/.." && pwd)
conf=$(mktemp /tmp/dosbox.XXXX.conf)
cat > $conf <<CONF
[sdl]
output=surface
[dosbox]
memsize=63
[cpu]
core=dynamic
cycles=max
[mixer]
nosound=true
[speaker]
pcspeaker=false
[autoexec]
mount c $TC
mount d $P
d:
set PATH=C:\\BIN
set GCC_EXEC_PREFIX=C:\\LIB\\
set C_INCLUDE_PATH=C:\\INCLUDE
set TMPDIR=C:\\TMP
cd \\
$1
exit
CONF
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy timeout ${2:-600} dosbox -conf $conf -noconsole >/tmp/dosbox.log 2>&1
rc=$?; rm -f $conf; exit $rc
