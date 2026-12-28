Second cold read of MA A2's plan, on the repairs after `cold-read-1.md` (2026-12-26; `counsel`, Opus, the same agent; the
plan was then 41 KB with the planning's own steps). The report as it was returned; the approved plan
(`.claude/plans/ma-a2-opaque-inline-asm.md`) holds the repairs of these twelve findings.

**Proceed after the changes.** I found no program that verifies wrongly under the new text. The repairs hold in direction, but item 4 now says one thing that would refuse most contracts with memory, and item 5 blocks OpenSSL's multiply statements as macros write them. As before, I only read and grepped; nothing ran.

## Findings

**1. GAP: one variable becomes two view parameters, so atoms lose their partner (item 4).**
- In a `requires` a scalar variable is its *saved* value. In an `ensures` a plain non-output "is its value". Read literally, `rp` is two different parameters in `requires(cerastes_owns_range(rp, n))` and `ensures(cerastes_owns_range(rp, ...))`.
- `atom_partners` (`src/vir/vir.cpp:2717`) compares places by parameter. The pair is then refused, and `bn_add_words` with it. It fails closed.
- **Change:** "a plain variable that is no output has one parameter, used in both clauses". An input that is just such a variable shares it.

**2. GAP: an atom's operand is a place, not a value.**
- Item 4 (a) saves "each scalar variable that a `requires` names". For an address-taken `x`, `requires(cerastes_owns(x))` names `x`, so the clone would put a by-value parameter under `owns`.
- That is the only way to give the footprint of an input `"r"(&x)`. Also, an `x` without a value would be reported `uninitialized`, although the atom reads nothing.
- **Change:** except the operand of `owns` and `reads` from the by-value rule and from the saving. A cell there is `*param`.
- Say the same for globals: item 2 gives them the reading of a function's contract, while item 4 calls them cells and saves them.
- A pointer variable that is itself a cell needs `cerastes_owns(*cerastes_old(p))` in the `ensures`. That also fails closed; one sentence is enough.

**3. GAP: `mul_add`, `mul` and `sqr` cannot state their product when the operand is `ap[0]` (item 5, acceptance 3).**
- The statement is accepted as written: no `memory` clobber, no written atom, `"m"(a)` is a value, and the encoder's atom covers `"+m"(r)`.
- But an `ensures` over `ap[0]` reads memory, so it needs `cerastes_reads(ap[0])`. A written atom needs a `memory` clobber, which these statements do not have.
- `m2a.c` hid this, because its `a` is a by-value parameter.
- **Options:**
  - Load the operand into a local first (`BN_ULONG a0 = ap[0];`) and state the contract over it. This is the cheaper option; the page and acceptance 3 must say it.
  - Let the encoder add a `reads` atom for an input that is a memory place. That is a new rule for Audit M.

**4. GAP: which contract forms an asm clause may hold is open.**
- Item 2 admits "the nodes a contract may hold". Item 5 names only `owns`, `reads` and the range atoms.
- The asm member builds its call itself, so it skips work that ordinary calls get: `string_arguments` (the `StrArg` of string atoms) and the stand-alone rule for predicate instances (record 0069 item 4).
- **Change:** refuse everything else by name, with pins: `owns_block`, `live`, `zeroed`, string atoms, predicate instances, `unfolding`, sequences.
- List which duties of `call_arguments` the member repeats, `--strict-init` for `MustInit` included, as A1's item 4 does. Audit V reads that list.

**5. GAP: the seeded fault for finding 1 of my first read cannot turn red.**
- The test gives `&s`, `s` a `static` local, to a block that owns only a global. The per-pointer rule now wants an atom reached through `s`, and item 2 forbids naming `s`. The program is refused with or without the fault.
- Every pointer input that passes has its variable named in the `requires`, so it is an argument anyway. Keep the sentence in item 4 (c) as defence in depth.
- **Change:** drop the fault or list it as equivalent. Keep the program as an `asm_memory` pin.

**6. FACT: §6's sentence on `mutate.py` is wrong.**
- The tool does mutate functions that hold an asm statement, and the arguments of every `CERASTES_*` macro (its docstring; line 471). Only the reader of declarations for the safe-direction bucket gives up.
- A stronger asm `ensures` that survives is an unexplained survivor, and the run exits 1.
- **Change:** add the entries to `tests/mutants-equivalent.txt`, or make `mutate.py` skip `CERASTES_ASM_*` arguments. Either is a place for §1.

**7. GAP: temporary refusals and pins (§4).**
- Part B refuses pointer inputs, clobbers, atoms and cell outputs with `asm_memory` "until Part C". Part A refuses every accepted form as `unsupported_statement`. A pin on any of these would flip later, against 1855 and invariant 1.
- **Change:** "a refusal that a later part lifts gets no pin; the status entry lists it". `asm_memory`'s first test must be a permanent refusal, such as a `memory` clobber without an atom.

**8. PLACE: `TwoReadingsDriverTests` in Part A.**
- `test_the_program_uses_every_macro` fails as soon as the header has the two macros. The program must also be *accepted*, which no asm block is in Part A.
- **Change:** exempt the two by name on every platform in Part A, and on macOS only from Part B.

**9. NARROWING: the per-pointer rule refuses more than it says.**
- `p + i` names two variables, so it is refused. Say "one *pointer* variable", or declare it.
- A one-past-end input (`end`) can hardly carry an atom. A null pointer constant names none.
- For `node->link`, an atom on `node->x` satisfies the wording, though 1856 promises an atom "on what it points to". Either refuse inputs that load a pointer, or weaken 1856.

**10. NARROWING: "two places through one pointer" is too wide.**
- Record 0060 item 3 limits range and element atoms. Two member atoms on one pointer are fine: `tests/memory/verifast/swap.c` has them.
- **Change:** refuse two *elements* through one pointer or in one array, and accept `q->a` beside `q->b`.
- Add the case the record also refuses: an output `p[i]` beside a footprint `owns_range(p, n)`.

**11. NIT: consistency.**
- §9 refuses "a `static` local ... as an operand"; item 3 refuses it only as an output. `"r"(s)` and `"m"(s)` pass item 3. Decide.
- 1857 says "four variables work" for `cpuid`. The models ran two outputs.
- §9's first list sends `static` locals, ghost variables and function pointers to A3. A3's scope sentence does not cover them; M8 does.
- `register` is not C++20, so those forms are C only, against acceptance 5's "in C and in C++".
- Item 4 (a) should list the address of a memory-place output, computed once.

**12. GAP: the planning's own steps.**
- Step 2 keeps `cold-read-1.md` only. Add `cold-read-2.md`.
- The cleanup should name the `m1b` run, if it is still going.
- Lane rule 7 wants the record number and question range in the handoff's §2 before any text uses them. Step 5 should say so.

## Checked, nothing found

- **Timing (i):**
  - `requires` and `cerastes_old` read saved values. Step (b) writes only plain locals, so memory at the call is the memory before the block.
  - A cell scalar read by value in a `requires` is right even when it is also an output or lies in the footprint under another name.
  - `cerastes_old(x)` by value and `cerastes_old(*p)` as memory agree, since nothing writes the cell between (a) and (c).
  - A variable that is an input and an output reads old in `requires` and new in `ensures`.
- **Arguments and analyses (i):**
  - An address saved in a temporary and then passed still reaches `leave`, through the fixpoint of `AddressFlow`.
  - Integer inputs passed at their own type cost no conversion check.
  - A pointer gets one `lifetime` row, but the per-pointer rule already asks for its permission.
- **Item 5 (ii):** `&x` works once finding 2 is fixed. An array that decays and `p + 1` name one variable. An `"m"` input of integer type is not pointer-typed. `bn_add_words`'s three pointers and three range atoms pass once finding 1 is fixed.
- **Item 3 (iii):** `"+r"(carry), "+d"(high)` and every other output of acceptance 3 are not touched. The test is decidable on the root variable; an alias under another name fails at the call.
- **Ownership (iv):** every part has an owner and no file has two. Part A is provable by lane rule 2: no accepted program, no changed row, one changed text.
- **Sessions (v):** the table, the Fable calls (one a session) and the tripwire agree with each other.
- **Models:** `m8`, `m8b`, `m9`, `m9b` and `m1` say in their logs what the plan says. `e7.log` had no `m1b` result when I read it, so "with or without the barrier" still waits for it.

*(Added by the planner: `e7.log` now holds `m1b.c`'s second run, "Silicon did not finish within 150 seconds". Finding 3 was
repaired the third way: under `cerastes_old`, and in a `requires`, an operand's own expression is its saved value (item 4,
table T-I), with the first option as T-I's other outcome.)*
