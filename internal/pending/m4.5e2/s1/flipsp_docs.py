# Flips P's console blocks (orchestrator): applied once, when Commit 3 (Flips P) is composed.
# Messages read from the Flips P build's maps (lane edg, build/e2-fp1-regen, 2026-12-02 20:1x UTC).
edits = {
 'doc/modules/ROOT/pages/error-messages.adoc': [("permission_error.c:13: error: permission: reads `*p` without owning it: the object it points to may have ended\n", "permission_error.c:13: error: permission: reads `*p` without owning it: the object it points to may have ended, or `p` may be one past the end of its object\n")],
 'doc/modules/ROOT/pages/tutorial/pointers.adoc': [
  ("pointers_swap_reads_q_error.c:15: error: permission: writes `*q` without owning it: the object it points to may have ended\n", "pointers_swap_reads_q_error.c:15: error: permission: writes `*q` without owning it: the object it points to may have ended, or `q` may be one past the end of its object\n"),
  ("pointers_reads_write_error.c:12: error: permission: writes `*p` without owning it: the object it points to may have ended\n", "pointers_reads_write_error.c:12: error: permission: writes `*p` without owning it: the object it points to may have ended, or `p` may be one past the end of its object\n"),
  ("pointers_scope_after_block_error.c:19: error: permission: reads `*p` without owning it: the object it points to may have ended\n", "pointers_scope_after_block_error.c:19: error: permission: reads `*p` without owning it: the object it points to may have ended, or `p` may be one past the end of its object\n")],
 'doc/modules/ROOT/pages/tutorial/structures.adoc': [("structures_point_write_y_error.c:19: error: permission: writes `p->y` without owning it: the object it points to may have ended\n", "structures_point_write_y_error.c:19: error: permission: writes `p->y` without owning it: the object it points to may have ended, or `p` may be one past the end of its object\n")],
}
for f, es in edits.items():
    s = open(f).read()
    for o, n in es:
        assert s.count(o) == 1, (f, o[:40], s.count(o))
        s = s.replace(o, n)
    open(f, 'w').write(s)
print("Flips P console blocks applied")
