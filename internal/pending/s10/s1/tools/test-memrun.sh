#!/usr/bin/env bash
# Self-test of memrun on harmless processes, in a slot directory of its own.
# shellcheck disable=SC2009 # ps with the full command line is what is wanted here
T=$(cd "$(dirname "$0")" && pwd); S=$(dirname "$T")
export MEMRUN_SLOTS="$S/slots-test"; rm -rf "$MEMRUN_SLOTS"; unset MEMRUN_HELD
m="$T/memrun"
echo "1 passthrough:"; "$m" sh -c 'echo out; echo err >&2; exit 3' 2>&1 | tr '\n' ' '; "$m" sh -c 'exit 3'; echo " status=$?"
echo "2 signal death:"; "$m" sh -c 'kill -TERM $$'; echo " status=$? (143 expected)"
echo "3 not found:"; "$m" /no/such; echo " status=$? (127 expected)"
hog='import time;a=[];
for i in range(60): a.append(bytearray(b"x")*(20*1024*1024)); time.sleep(0.05)
time.sleep(30)'
echo "4 limit, hog in a group of its own, a child of the command:"
MEM_ONE=300M "$m" python3 -c "import subprocess,sys; subprocess.run([sys.executable,'-c',sys.argv[1]],process_group=0); print('NOT KILLED')" "$hog"; echo " status=$? (137 expected)"
echo "  hogs left: $(ps -axo command= | grep -c '[b]ytearray(b\"x\")')"
echo "5 width 1, two runs of 2 s one after the other:"; t0=$(date +%s)
S10_SHARE=w S10_RUNS=1 "$m" sleep 2 & S10_SHARE=w S10_RUNS=1 "$m" sleep 2 & wait; echo "  $(( $(date +%s)-t0 )) s (4 expected)"
echo "6 width 2:"; t0=$(date +%s); S10_SHARE=v "$m" sleep 2 & S10_SHARE=v "$m" sleep 2 & wait; echo "  $(( $(date +%s)-t0 )) s (2 expected)"
echo "7 the cap of 9 over all shares, 10 runs of 2 s:"; t0=$(date +%s); for i in $(seq 10); do S10_SHARE=c$i "$m" sleep 2 & done; wait; echo "  $(( $(date +%s)-t0 )) s (4 expected)"
echo "8 nested, width 1:"; S10_SHARE=n S10_RUNS=1 /usr/bin/timeout 20 "$m" "$m" echo inner; echo "  status=$?"
echo "9 TERM to memrun ends the command's processes, also in another group:"
/usr/bin/timeout 2 "$m" python3 -c 'import subprocess; subprocess.run(["sleep","4242"],process_group=0)'; echo "  status=$? (124 expected)"
echo "  sleeps left: $(ps -axo command= | grep -c '^sleep 4242$')"
echo "10 what the command leaves behind is ended:"; "$m" sh -c 'sleep 4243 & echo started'; echo "  left: $(ps -axo command= | grep -c '^sleep 4243$')"
echo "11 a killed memrun frees its slot:"
S10_SHARE=k S10_RUNS=1 /usr/bin/timeout -s KILL 2 "$m" sleep 6; echo "  status=$?"; t0=$(date +%s); S10_SHARE=k S10_RUNS=1 "$m" true; echo "  next run started after $(( $(date +%s)-t0 )) s (0 expected)"
rm -rf "$MEMRUN_SLOTS"
