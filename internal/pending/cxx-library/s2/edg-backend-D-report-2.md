# edg-backend-D, report 2: condition (4) in the stricter form (the coordinator's point 2)
Diff (against w3, src/ only, applies to W): S/edg-backend-D/d.diff, also S/frozen/edg-backend-D-c2/source.diff.
(4) now looks past `#` lines as past `_Pragma(..)`. Self-test 1787 checks (new row: `__extension__` before a `#` line is refused; the
accepted rows behind `;` and the linkage `{` stay). Flips on clang4, 25,957 runs each, default and libc++: none (the 57 fixture-directory rows
rerun in their own trees: none). No ordinary shape found that it refuses. Frozen: S/frozen/edg-backend-D-c2 (binaries, env.sh, README).
