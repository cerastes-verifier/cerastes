# One pass over an --il_display listing: keep a one-line summary of every constant that has a position, track the
# largest line sequence number, and at the end print the constants of the last `span` lines of the translation unit
# (the primary file's own lines), then every local-expr-node-ref whose referrer is a constant or a type.
function flush() {
  if (hdr != "" && ps != "") {
    n++; seqof[n]=ps+0;
    line[n]=sprintf("%s L%s:%s..%s val=%s%s%s%s%s %s", hdr, "@" ps, pc, epos, val, (expr?" EXPR":""), (lref?" LOCALREF":""), (otype?" ORIGTYPE":""), (call?" CALL":""), extra);
    if (ps+0 > maxseq) maxseq=ps+0;
  }
  hdr=""; ps=""; pc=""; epos="-"; val="?"; expr=0; lref=0; otype=0; call=0; extra="";
}
/^(func|file)-scope constant@/ { flush(); hdr=$1 " constant"; next }
/^(func|file)-scope local-expr-node-ref@/ { flush(); inref=1; next }
/^$/ { flush(); inref=0; next }
inref && /referrer:/ { refs[++nr]=$0; next }
hdr != "" {
  if ($1 == "decl_position.seq:") ps=$2;
  if ($1 == "decl_position.column:") pc=$2;
  if ($1 == "end_position.seq:") es=$2;
  if ($1 == "end_position.column:") epos=es ":" $2;
  if ($1 == "expr:") expr=1;
  if ($1 == "local_expr_ref:") lref=1;
  if ($1 == "orig_type:") otype=1;
  if ($1 == "is_result_of_constexpr_call:") call=1;
  if ($1 == "kind:") extra=extra $2 " ";
  if ($1 == "integer_value:") val=$2;
}
END {
  flush();
  printf "max seq %d; constants with a position in the last %d lines:\n", maxseq, span;
  for (i=1;i<=n;i++) if (seqof[i] > maxseq-span) { l=line[i]; sub("@" seqof[i], "-" (maxseq-seqof[i]), l); print "  " l }
  printf "local-expr-node-refs with a constant or type referrer: %d; the last 6:\n", nr;
  for (i=(nr>6?nr-5:1); i<=nr; i++) { r=refs[i]; gsub(/@[0-9a-f]+/, "", r); print "  " r }
}
