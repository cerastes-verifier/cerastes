# il-analyst report 1 (M4.5f5 session 4, Part D): drafts ready, src/ not yet edited (waiting for EDIT)

Outcome: the three items are drafted as ONE patch, `build/m4.5f5/s4/il-analyst.patch` (`git apply --check -p1` passes against HEAD 007d2482 [R]).
Not applied, not built, the new case not run. Drafts: `build/m4.5f5/s4/il-analyst-drafts/{a,b}/` (a = HEAD copy, b = edited, both clang-format-clean: the pinned 23.1.3 over `b/` changes nothing [R]).

## Item 1: check.cpp payload backstop, positive form (`payload_refusal`, check.cpp:1354-1364 at HEAD)
New loop body: `if (pm.type.is_int() || pm.type.is_bool() || pm.type.is_ptr()) continue;` else return "a payload whose structure has <X> '<name>' is M8, record 0073 item 1", with X = "an array member" (is_array), "a structure member held by value" (is_struct), else "a member that is no integer, `bool` or pointer". The two old texts are byte-identical (same concatenation) [R: patch].
Enumerations: VIR has them as Kind::Int (vir.h:71-97 comment "an enumeration only itself", Kind::Int) so `is_int()` admits them [R: vir.h:89-97, 130].

Agreement, kind by kind (vir.h:89-97, `Type::Kind` = Void, Bool, Int, Ptr, Struct, Array) [R]:
| Kind | old (refuse Array/Struct, admit the rest) | new (admit Int/Bool/Ptr) | agree |
| Void | admitted | refused ("a member that is no integer, `bool` or pointer") | DIFFER |
| Bool | admitted | admitted | yes |
| Int (enumerations, char, any width) | admitted | admitted | yes |
| Ptr (any pointee, null pointee included) | admitted | admitted | yes |
| Struct | refused, "a structure member held by value" | same text | yes |
| Array | refused, "an array member" | same text | yes |
The only differing kind is Void. No program reaches the backstop with a Void member:
- The front end refuses it first: probe `build/m4.5f5/s4/il-analyst-drafts/probe/void_member.c:2` (`struct rec { int id; void v; };`) run through `build/cerastes verify ... --cerastes_verify_selftest=silicon_timeout` printed `error #70: incomplete type "void" is not allowed` and `1 error detected` [R: output produced this session].
- The reader refuses it too: `encode.cpp:36244-36256` (`default:` arm of the member switch: `mt = vtype(f->type, true); if (!mt.ok || mt.t.is_void()) { refuse(fp, "a member of the type ...") ... continue; }`) [R]; a pointer to void is a Ptr (admitted by both rules) and a bare Void member never reaches add_member (encode.cpp:36362).
- check_program's own member loop (check.cpp:470-557 at HEAD) refuses any member that is no struct/pointer/array and `!scalar_type` (check.cpp:362-369, Bool or Int only) with "is not a bool, an integer, a pointer or a struct", for the payload structure as for every structure [R].
- No self-test builds a Void member of a payload structure: the payload structures in selftest_cases60.inc are `pay_record` (int members, and an array/struct member for the two rc twins) [R: selftest_cases60.inc:62-68, 454-465]; `partp_payload_pointee_void_refused` is a void POINTEE (not a struct), which never enters the loop [R: the line of the case, selftest_cases60.inc:394 at HEAD].
So no verdict, rejection text or corpus line changes; the self-test expects tag/text prefixes "a payload whose structure has an array member 'a'" and "...a structure member held by value 'in'" are unchanged [R: selftest_cases60.inc:454-465].
(The mirror in encode.cpp ~36678 "agreement net" is edg-backend's; this change does not touch it. The size of the new refusal reaches no program, so the two stay equal on every reachable input.)

## Item 2: selftest_cases60.inc:466
"M4.8 backstop (the reader refuses it first)" -> "M8 backstop (check_program's refusal; the reader refuses it first)". The code's text is check.cpp:6135-6137 "... record 0073 \"Not built\": M8; hand the node over folded, as an instance" [R].

## Item 3: new case `partp_loop_rows_name_the_payload` (lc, in define_part_p_cases after `partp_call_rows_name_the_payload`)
Builds `f(e)` requires/ensures the instance over `e` (plus `e != NULL`), a counting loop whose invariant holds `pay_inst(d)` over a local copy `d` (the shape of `listpb_list_instance_in_a_loop_invariant`, selftest_cases54.inc:326-340) and `require_map("permission", ...)` for:
- entry: "this loop begins without owning the whole allocation `d->rec` points to: the loop's invariant needs the list `d` owns, and cerastes folds one node back on demand"
- back edge: "an iteration of this loop ends without owning the whole allocation `d->rec` points to: the loop's invariant needs the list `d` owns, and cerastes folds one node back on demand"
Source of the texts: today's maps of the two tests, generated with the regeneration hook into `build/m4.5f5/s4/il-analyst-drafts/probe/{entry,back_edge}.vpr.map` (from `build/cerastes` as built at Dec 9 13:15; HEAD's binary is assumed, not confirmed): entry.vpr.map:37-46 (26:32 "this loop begins without owning the whole allocation `e->rec` points to: ...", categories internal then permission) and :113-122 (33:3 "an iteration of this loop ends without owning ..."); back_edge.vpr.map:20-29 and :113-122 [R]. Code: lower.cpp:10150-10157 (wmsg), 10224 (payload_rows with loop_why) [R].
Adds 1 case to the VIR self-test count; no existing case changes.
UNVERIFIED [I]: the case was not run (no build). Risks the first run may show: (a) the instance's arg text is "d" (set by `pay_inst(..., "d")`) and the noun "list" (node_noun of a one-link node); (b) the loop's entry rows being emitted for a function whose instance is a copy; both are what the listpb case and lower.cpp suggest. If the first run fails on the text, I correct the text only after seeing the quoted map (reason in the case header).

## For the orchestrator
- EDIT needed to apply: `git apply -p1 build/m4.5f5/s4/il-analyst.patch` from the worktree; no other file touched. Build and `--expect-passed` of the VIR self-test (count +1) are edg-backend's.
- Stale texts noted but not mine: the two loop tests' header lines 4 ("names the node", Audit P note 5) are test files (test-mutator's; a Pins comment, not an expect line).
- No processes started or left running.
