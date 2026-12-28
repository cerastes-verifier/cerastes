#!/usr/bin/env bash
# on the old computer, in the lane: tc_query.sh <compile-db dir> <out>  -- cross-check of the deprecation passes by the AST
# (clang-query, unpatched tree): every call of a constant-copying function and every copy (assignment or construction) of
# a_constant, an_operand, an_arg_operand.  Lines "file:line:col: note: "ID" binds here".
set -euo pipefail
db=$1; out=$2
cmds=$(mktemp)
echo "set bind-root false" > "$cmds"
for n in copy_constant copy_constant_full i_copy_constant_full make_constant_operand make_string_constant_operand alloc_shareable_constant \
         alloc_unshared_constant alloc_unshared_constant_full alloc_unshared_constant_in_region copy_unshared_constant move_local_constant_to_il \
         alloc_node_for_constant extract_constant_from_operand copy_constant_for_operand copy_constant_for_constexpr_evaluation \
         copy_constant_for_rescan_if_needed make_node_from_operand make_node_from_operand_for_expr_list alloc_node_for_constant_operand clone_operand \
         unshared_constant_from_operand extract_constant_from_operand_with_fs_fixup make_template_param_constant_from_operand; do
  echo "match callExpr(callee(functionDecl(hasName(\"$n\")))).bind(\"CALL_$n\")" >> "$cmds"
done
for c in a_constant an_operand an_arg_operand; do
  echo "match cxxOperatorCallExpr(hasOverloadedOperatorName(\"=\"), callee(cxxMethodDecl(ofClass(hasName(\"$c\"))))).bind(\"ASSIGN_$c\")" >> "$cmds"
  echo "match cxxConstructExpr(hasDeclaration(cxxConstructorDecl(anyOf(isCopyConstructor(), isMoveConstructor()), ofClass(hasName(\"$c\"))))).bind(\"CONSTRUCT_$c\")" >> "$cmds"
done
python3 -c 'import json,sys; print("\n".join(sorted({e["file"] for e in json.load(open(sys.argv[1]+"/compile_commands.json"))})))' "$db" |
  { d=$(mktemp -d); xargs -P 8 -I{} sh -c 'clang-query-21 -p "$0" -f "$1" "$3" 2>/dev/null | grep "binds here" > "$2/$(basename "$3").q"' "$db" "$cmds" "$d" {} || true; cat "$d"/*.q > "$out"; rm -r "$d"; }
rm -f "$cmds"
