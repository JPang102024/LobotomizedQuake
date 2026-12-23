#!/bin/bash
# show.sh NAME... -- compact listing of asm regions (one line per region)
cd "$(dirname "$0")/.."
for n in "$@"; do echo "=== $n"; grep -vE '^!|^\s*\.text|\.global' asm/$n.S | tr -d '\r' | sed 's/^\t//; s/\t/ /g' | paste -sd ';' ; done
