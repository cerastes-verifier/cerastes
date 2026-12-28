#!/usr/bin/env bash
# on the old computer, in the lane: every memcpy/memmove whose argument points to a constant or an operand (clang-query over
# the throwaway build's compile database $1; output to $2)
set -euo pipefail
db=$1; out=$2
Q='match callExpr(callee(functionDecl(hasAnyName("memcpy","memmove","__builtin_memcpy","__builtin_memmove","bcopy"))), hasAnyArgument(ignoringParenCasts(hasType(hasCanonicalType(pointsTo(hasCanonicalType(recordType(hasDeclaration(recordDecl(hasAnyName("a_constant","an_operand","an_arg_operand","an_expr_rescan_info_entry")))))))))))'
python3 -c 'import json,sys; print("\n".join(sorted({e["file"] for e in json.load(open(sys.argv[1]+"/compile_commands.json"))})))' "$db" |
  xargs -P 8 -I{} sh -c 'clang-query-21 -p "$0" {} -c "set bind-root true" -c "$1" 2>&1 | grep -A2 "binds here" ' "$db" "$Q" > "$out" || true
