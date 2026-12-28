#!/usr/bin/env bash
# on the old computer, in the lane: tc_writes.sh <compile-db dir> <out>  -- every write (and every address-of) of
# a_constant::expr and ::local_expr_ref (and of the local_expr_ref inside its template_param variant), by clang-query.
set -euo pipefail
db=$1; out=$2
cmds=$(mktemp)
# a member of a_constant itself; a member of a struct nested in a_constant (the tpck variant)
own='memberExpr(member(fieldDecl(hasName("FIELD"), hasParent(recordDecl(hasName("a_constant"))))))'
nested='memberExpr(member(fieldDecl(hasName("FIELD"), hasAncestor(recordDecl(hasName("a_constant"))), unless(hasParent(recordDecl(hasName("a_constant")))))))'
{
  echo "set bind-root false"
  for f in expr local_expr_ref; do
    for kind in own nested; do
      m=$own; [ $kind = nested ] && m=$nested
      m=${m//FIELD/$f}
      echo "match binaryOperator(isAssignmentOperator(), hasLHS(ignoringParenImpCasts($m))).bind(\"WRITE_${kind}_$f\")"
      echo "match unaryOperator(hasOperatorName(\"&\"), hasUnaryOperand(ignoringParenImpCasts($m))).bind(\"ADDR_${kind}_$f\")"
    done
  done
} > "$cmds"
d=$(mktemp -d)
python3 -c 'import json,sys; print("\n".join(sorted({e["file"] for e in json.load(open(sys.argv[1]+"/compile_commands.json"))})))' "$db" |
  xargs -P 8 -I{} sh -c 'clang-query-21 -p "$0" -f "$1" "$3" 2>/dev/null | grep "binds here" > "$2/$(basename "$3").q"' "$db" "$cmds" "$d" {} || true
cat "$d"/*.q > "$out"
rm -r "$d" "$cmds"
