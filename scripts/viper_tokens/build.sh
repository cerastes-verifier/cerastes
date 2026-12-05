#!/usr/bin/env bash
# Builds build/tools/viper-tokens.jar (record 0067, item 17) from ViperTokens.java with the pinned
# JDK 17's javac against the pinned silicon.jar.
# Usage: build.sh [silicon.jar [java]]   (default: SILICON_JAR and CERASTES_JAVA, from build/env.sh)
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
silicon="${1:-${SILICON_JAR:-}}"
java="${2:-${CERASTES_JAVA:-}}"
if [[ -z "$silicon" || -z "$java" ]]; then
  # shellcheck disable=SC1091
  [[ -f "$root/build/env.sh" ]] && . "$root/build/env.sh"
  silicon="${silicon:-${SILICON_JAR:-}}"
  java="${java:-${CERASTES_JAVA:-}}"
fi
[[ -n "$silicon" && -n "$java" ]] || { echo "viper_tokens: no SILICON_JAR or CERASTES_JAVA (run scripts/bootstrap.sh)" >&2; exit 1; }
[[ -f "$silicon" ]] || { echo "viper_tokens: $silicon is missing" >&2; exit 1; }
bin="$(dirname "$java")"
[[ -x "$bin/javac" && -x "$bin/jar" ]] || { echo "viper_tokens: no javac and jar beside $java (the pinned JDK 17 is a JDK)" >&2; exit 1; }
out="$root/build/tools"
classes="$(mktemp -d "$out.XXXXXX" 2>/dev/null || { mkdir -p "$out"; mktemp -d "$out.XXXXXX"; })"
trap 'rm -rf "$classes"' EXIT
mkdir -p "$out"
"$bin/javac" -Xlint:all -Werror --release 17 -cp "$silicon" -d "$classes" "$root/scripts/viper_tokens/ViperTokens.java"
# the hash of the source goes into the jar: the lint's check refuses a jar that is not the one of the source (a stale jar prints no records it would need)
python3 -c 'import hashlib, sys; print(hashlib.sha256(open(sys.argv[1], "rb").read()).hexdigest())' "$root/scripts/viper_tokens/ViperTokens.java" > "$classes/viper-tokens.src.sha256"
"$bin/jar" --create --file "$out/viper-tokens.jar" --main-class ViperTokens -C "$classes" .
echo "viper_tokens: built $out/viper-tokens.jar"
