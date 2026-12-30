# edg-backend X2: C9 repaired after Audit X (state at hand-back; RX has since refused it, X3 takes over)
Tree S/xs-wt = 72c47ad6dc + S/x-final.diff (sha256 d00db49d..), C9 alone = S/frozen/x5. -Werror, format ok, --selftest 6019 (5849 + 97 X + 73 mine). No counsel call.
Ran on x5: C++ scan both libraries 13931 runs, 0 differ; X's attacks x5/xs5/lc5: 0 verified, C9 19 each; 328 audit-X programs on M/xs5 (x5 + s.diff): 24 accepted, same as xs2, plus nm_cls now both libs (alln_* cut by h.sh's 120 s under load). Nothing of mine still runs.
## Parser (two_readings.cpp, WrittenLists; `m_k`, `m_half` for `>>`)
judge: is `<` a list (found/member/closes_somewhere) then list(). list: `<` [argument {`,`}] close(). argument: integer|true|false, else type(). type: cv, fundamentals or one name(), then declarator().
name: [elaborated|typename] [::] parts; a part with list -> template_named()+list(); qualifier -> qualifies(); last -> type_named() (no counted constant; function_hides() in a parameter or before `(`).
declarator: {`*`|member_pointer()} [&|&&] [group beginning * & && C::*] {[n]|one parameter_list()+cv/ref/noexcept}. parameter_list: type [identifier if declarator not composite] , [...] ).
constant_counts, found_by_text, read_namespace (all words to `{`/`=`; aliases), read_directive (std, cerastes, program's own, else everything). Encoder: record_written_names, written_homes, bits in verify_config.h.
## For X3
- record_written_names gives MEMBER functions no function bit (RX 2), on purpose against `data`; RX's fix counts them behind `::` only.
- A source_correspondence's parent_scope is NULL for some member entities (member enums' iek_constant entries made `symbol`/`value` count as global under libc++). RX's `K`: likely a template-parameter constant taken as global by global_constant(nullptr).
- cerastes.h has a function `string`: any function bit must keep `std::function<void(const std::string&)>` accepted (M/every/run.sh checks this kind of thing).
- Open, mine, not in RX: a parameter identifier is not checked. `struct a{..}; int a[3];` makes `bool(a && x)` an expression (compilers differ with a trait constant x); older rules refused every x I tried (M/var/v2-v4). One line: in parameter_list refuse a constant_counts identifier after `* & &&`.
- format.sh rewraps lines: scripted edits must match the formatted text. EDG includes need the real build (M/build.sh, S/xs-wt/build/env.sh made by hand).
## Tools and sets (M = S/edg-backend-X2)
M/build.sh; S/edg-backend-X/scanlib.py (X_LIB=...; `<tree> <bindir> 5 <out> all`, out written at end, 25+ min); M/aud/h.sh (hook verdict both libs), p.sh (prover + compilers).
M/rnd/gen.py <seed> <n> + harness.cpp (link: ninja's cerastes link with verify_main's main renamed by objcopy): ~4000 accepted types compared g++/clang, 0 name differences.
M/fn{,2,3}/ (function templates, run.sh), M/every/ (everyday std::function lists), M/atk_all.sh + run_atk_*.sh, M/ok1b.cpp, S/edg-backend-X/ok/.
