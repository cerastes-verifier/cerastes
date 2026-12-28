#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1
f="$1"; B=$S/frozen/${BIN:-h1c}/cerastes
out=$(timeout 60 "$B" verify "$f" --cerastes_verify_selftest=silicon_timeout 2>&1 </dev/null | tr '\0' '@'); 
case "$out" in *"Silicon did not finish"*) v=ACC;; *"internal error"*) v=INTERNAL;; *) v=ref;; esac
case "$f" in *.cpp) a=$S/il-analyst/pp_cxx.args ;; *) a=$S/il-analyst/pp_c.args ;; esac
mapfile -t args < $a
n=$($B --cerastes_preprocess annotated cerastes "${args[@]}" "$f" 2>/dev/null </dev/null | tr '\0' '@' | grep -a -o 'r == [0-9N]*' | head -1)
printf '%-24s %-8s pp:[%s] %s\n' "$(basename $f)" $v "$n" "$(echo "$out" | grep -a -E 'error( #|:)' | grep -v 'detected in' | head -1 | sed 's#"[^"]*/k/#"#g' | cut -c1-${W:-150})"
