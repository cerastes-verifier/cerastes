#!/usr/bin/env bash
# seq.sh <log> <file>...: wait until no verifier run of this planning is alive, then run the files one at a time.
P=/tmp/claude-1000/s/440415692337/scratchpad/a1
log="$1"; shift
while pgrep -f 'frozen/base/cerastes verify /tmp/claude-1000/s/440415692337' >/dev/null; do sleep 3; done
for f in "$@"; do "$P/run.sh" "$P/$f" 2>&1 | tail -4 >> "$log"; echo "---" >> "$log"; done
echo DONE >> "$log"
