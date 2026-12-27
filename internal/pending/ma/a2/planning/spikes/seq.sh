#!/usr/bin/env bash
# seq.sh <log> <file>...: the files one at a time through run.sh (A2's planning; never two verifier runs at once).
P=/tmp/claude-1000/s/747497266211/scratchpad/a2
log="$1"; shift
for f in "$@"; do "$P/run.sh" "$P/models/$f" 2>&1 | grep -v '^\s*$' | tail -5 >> "$log"; echo "---" >> "$log"; done
echo DONE >> "$log"
