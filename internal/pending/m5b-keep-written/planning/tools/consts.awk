# Summarise every constant entry of an --il_display listing from line `from` on:
# address, position, end position, value, and which of the fields that matter are present.
function flush() {
  if (hdr != "") printf "%s pos=%s end=%s val=%s%s%s%s%s%s%s%s\n", hdr, pos, epos, val, (expr?" EXPR":""), (lref?" LOCALREF":""), (otype?" ORIGTYPE":""), (call?" CALL":""), (implicit?" IMPLICIT_ELEM":""), (npc?"":" (no-npc-ruled-out)"), (extra!=""?" "extra:"");
  hdr=""; pos="-"; epos="-"; val="?"; expr=0; lref=0; otype=0; call=0; implicit=0; npc=0; extra="";
}
BEGIN { hdr=""; pos="-"; epos="-"; val="?" }
/^(func|file)-scope constant@/ { flush(); if (NR >= from) hdr=$0; next }
/^$/ { flush(); next }
hdr != "" {
  if ($1 == "decl_position.seq:") ps=$2;
  if ($1 == "decl_position.column:") pos=ps ":" $2;
  if ($1 == "end_position.seq:") es=$2;
  if ($1 == "end_position.column:") epos=es ":" $2;
  if ($1 == "expr:") expr=1;
  if ($1 == "local_expr_ref:") lref=1;
  if ($1 == "orig_type:") otype=1;
  if ($1 == "is_result_of_constexpr_call:") call=1;
  if ($1 == "implicit_aggr_element:") implicit=1;
  if ($1 == "null_pointer_constant_ruled_out:") npc=1;
  if ($1 == "kind:") extra=extra $2 " ";
  if ($1 == "integer_value:") val=$2;
  if ($1 == "is_simple_zero:" || $1 == "implicit_cast:" || $1 == "explicit_cast_applied:" || $1 == "is_named_constant_definition:" || $1 == "nullptr_keyword:" || $1 == "partial_aggr_value:" || $1 == "is_partially_initialized:" || $1 == "explicit_braces_on_aggregate:") extra=extra $1 " ";
}
END { flush() }
