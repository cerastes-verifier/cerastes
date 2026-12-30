# edg-backend X4: C9 (ii) finished. No wrong program found; no code edited after X3's source
**Outcome.** S/x-final2.diff rewritten (src only, sha256 7d8d915173fd20bb..), S/frozen/x6 anew (HEAD 72c47ad6dc + it, built 20:40:05Z;
old stale files in S/edg-backend-X4/). Session tests: 75 pass, 5 fail, exactly the expected five. C++ scan, both libraries: 13931 runs,
0 differ each. --selftest 6060 (X2's 6019 = 5849 + 97 + 73, plus X3's 41). format.sh conforms. No counsel call.
**The 5 failures** (each writes `std::remove_const_t<std::add_const_t<int>>` as accepted; refused by (ii); not edited):
tests/scalar/template_list_everyday.cpp L30, template_list_everyday_libcxx.cpp L28, template_list_using_std.cpp L25,
tests/scalar/negative/template_list_everyday_wrong.cpp L22, template_list_using_std_wrong.cpp L26.
**The last two changes, attacked** (S/edg-backend-X4/{b,au,tp,ctor}/): (a) `C::C`, `D::D` in a list: the front end and both compilers
reject them as types. (b) local, static local, enclosing block, if-init, structured binding, reference, block extern, local enum, using,
`using enum`, lambda capture: C9. Template parameter that hides a type: the scan accepts it, but every template of a verified file is
refused ("a template is not supported"), so it is unreachable; **M5 must count it** (the text says "a template's parameter is no entity").
**C9 (ii) against the text:** grammar, names, alias templates, the handed-on members, traits, typedef steps: as written.
- Code refuses, text accepts: (1) any class template named `is_*` / `has_*` (uninstantiated traits, `refused_template`): the text does not
  say it, add it. (2) a name with a list behind a class qualifier that is also a constant or member function of the library, with no
  literal behind (text: "a constant counts only where a literal follows").
- Code accepts, the letter of the text refuses: (1) a constructor is not counted as a "member function"; (2) a local or parameter counts
  only for an unqualified name (no `::` finds one). Both want a word in the text. (3) template parameters are skipped (as written, see M5).
- (iv) is applied where a list is written (`name<`), not at every later naming of the instance; that list itself is what is refused.
  (i), (iii) read, as written; (v) not re-read, its test passes.
**For the status/record wording (CHECK-TYPEDEF):** `typedef std::pmr::vector<int> V; std::vector<V>` is REFUSED (the alias is on the way),
as is `using V = ..`. "a typedef of its own" is wrong unless it is a typedef of the class: `typedef std::vector<int,
std::pmr::polymorphic_allocator<int>> V;` passes, so does `std::vector<std::pmr::string>` (a library typedef). The text itself is right.
**Runs on xs6 = HEAD + s-final.diff (NOT s-final2.diff) + C9** (S/edg-backend-X4/xs6); rerun on the join with the newer part S:
- 609 programs (RX b*, his ev, rest.list, X's ok, conj, every, ev2, words): verdicts of RX's 219 and rest.list's 233 equal X3's. 131 have a
  run that reaches Silicon; 46 claims equal all four compiler builds, 7 claims differ and the real prover refutes all 14 runs, 78 have no
  `r == N` claim (of them the 6 with sizeof were proved: exit 0; values not compared).
- Forced C9 scan (other rules' refusals skipped) over all.list's 780: 237 pass it. Compilers differ on 16 of those; all 16 are refused
  on xs6 by older rules (builtin, noexcept, alignas, array bounds, #line, class template, system global, member call):
  S/edg-backend-X4/s0-disagree-verdict.txt.
- Type-level generator (S/edg-backend-X4/gen): no expression on which compilers differ reaches Silicon (keys A, B, AD); forced scan of its
  117 programs: C9 under libstdc++ for all (libc++: 12 do not compile).
**Not run:** check.sh and script self-tests; the generator's compile steps 1 and 2 (X3's step files reused); no new self-test row for
(a)/(b) beyond X3's; nothing on s-final2.diff. Nothing of mine still runs; xs6-wt holds W's version of the one changed existing test.
