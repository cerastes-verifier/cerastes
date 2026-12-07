#!/bin/bash
# Spike S58 (e): the driver's `java` for the spike build.  Runs the real JDK 17 java; when the .vpr (the last
# argument, in the working directory) declares a predicate (a line starting `predicate `), adds
# --exhaleMode=2 before the file.  Logs each decision to $SPIKE_E_LOG when that is set (the driver's
# environment for Silicon is clean, so the log path is fixed below).
real=/usr/lib/jvm/java-17-openjdk-amd64/bin/java
vpr="${!#}"
log=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/spike-e/wrap.log
if [[ -f "$vpr" ]] && /usr/bin/grep -q '^predicate ' "$vpr"; then
  args=("${@:1:$#-1}" --exhaleMode=2 "$vpr")
  printf 'predicate  %s\n' "$(printf '%q ' "${args[@]}")" >> "$log"
  exec "$real" "${args[@]}"
fi
printf 'plain      %s\n' "$(printf '%q ' "$@")" >> "$log"
exec "$real" "$@"
