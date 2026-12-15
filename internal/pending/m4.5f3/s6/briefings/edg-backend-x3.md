# edg-backend-x3 (M4.5f3 session 6): Audit X's fix round for Part X (about 60 minutes)

Read: `build/m4.5f3/s6/briefings/common.md` (the rules), `build/m4.5f3/s6/briefings/edg-backend-x.md` (Part X's
briefing: files, proofs, the STOP on `src/vir`/`src/viper`), the previous instance's state
`build/m4.5f3/s6/edg-backend-x2-state.md` and its reports 2 and 3 (`build/m4.5f3/s6/edg-backend-x2-report-2.md`,
`-3.md`: the design as built, `proof.sh`, `probe.sh`, `twin.sh` under `build/m4.5f3/s6/edg-backend-x2/`), and **Audit
X's report `build/m4.5f3/s6/auditor-report-3.md`** (its probes under `build/m4.5f3/s6/audit-x/p/`). Role files:
`build/m4.5f3/s6/edg-backend-x3-report-<k>.md`, `-state.md`, scratch `build/m4.5f3/s6/edg-backend-x3/`. Share 6.
The working tree holds Part X uncommitted (build/ = `frozen/x4`); you continue from it.

**Fix, each by positive identification, each with its probe before and after:**
1. **Should-fix 1:** a lemma body cannot use a class-typed parameter or local (`encode.cpp` about 36143 to 36158: the
   sweep that refuses every variable with EDG's `address_taken` after a lemma body is read; a member call's implicit
   object and the copy constructor's `const seq&` argument set that flag). Excuse exactly those two bindings of a
   class-typed lemma parameter or local: the object operand of an `eok_dot_member_call` of a routine `seq_class`
   identifies as the header's, and the argument of the header's copy constructor (and of the header's `operator=`
   in a ghost assignment, if it reaches there): the variable is excused only when **every** address-taking use of it
   is one of those (say how you establish that: a walk of the lemma body's IL counting the uses that set the flag;
   if you cannot tie each one, keep the refusal and say so). The audit's probes `p/lemma_b.cpp` to `lemma_g.cpp` must
   then verify (`lemma_c_spelling.c` is the C twin), and a lemma that really takes an address must stay refused.
2. **Should-fix 2:** delete the dead `!=` branch (`encode.cpp` about 26074, the one taken only when the `eok_not`
   itself is compiler-generated, and the `not_node` leg of `class_member_call` about 25753): `s != t` is the ordinary
   `!` over the class `==`. Correct `internal/il-inventory.md` (about line 9779) and `internal/encoding.md` (about
   2420) to what `--il_display` prints (the audit's `il1.il`, `il2.il`).
3. **Parity with the C spelling for the shapes of should-fix 3 (c):** a ghost local of the class with no initializer
   (`CERASTES_GHOST(cerastes::seq<int> g);`) is refused as record 0074 item 13 requires an initializer (tag and text as
   the C spelling's refusal of a ghost local without one); `(void)(g = S(2))` as a ghost statement gets whatever the C
   spelling gives `(void)(g = 2)` (test it on the C side first; if C refuses, refuse; if C accepts, keep). The other
   (c) shapes (a default argument of the class type, operator-function syntax, explicit template arguments, `s.S::size()`)
   stay accepted: they are calls of the header's routines; the test-mutator adds their tests.
4. **Note 4:** `names_seq_class` (about `encode.cpp:13917`) also follows a pointer-to-member type and a routine type,
   so `sizeof` of either that names the class in code is refused like the others. **Note 6:** `first_pure_write` (about
   11369) tests the `dynamic_init` kind before reading `variant.expression`. **Note 8:** say whether the type names
   in the texts ("`char16_t`" for `unsigned short`, "`char`" for `signed char`) are Part X's or the C spelling's (run
   the C spelling on `frozen/base`); fix only if Part X's.

**Proof:** build, freeze `build/m4.5f3/s6/frozen/x5/`; `proof.sh` against the Q1 commit's regeneration (every
existing `.vpr` and map identical, self-test identical, rejections 0 MISMATCH, rejtexts as x4's list) and against x4
(list every difference: only the fixed shapes' outputs may change); `format.sh --check`. Report 1 with the diff by
function, each fix's before/after, the proof's numbers. Hold after x5 (no rebuild without the orchestrator's word).
