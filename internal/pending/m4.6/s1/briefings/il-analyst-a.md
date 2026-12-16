# il-analyst, M4.6 session 1: Part A (`check.cpp`'s twin of item 1's exception; self-test cases)

Read first: `build/m4.6/s1/briefings/common.md`; the plan `.claude/plans/m4-6-chars-and-strings.md` §1 and §3;
**record 0075** (`internal/decisions/0075-chars-and-strings.md`, filed: item 1 closely); record 0061 item 3 and its
question 261 (`internal/decisions/0061-quantifiers.md`, search "261"); the P93 report's finding F1
(`build/m4.6/s1/edg-backend-report-3.md` §1 and the minimal pairs in `build/m4.6/s1/p93/f/min/`). Record 0075 wins
over the plan. **Your files:** `src/vir`, `src/viper` (you are the one holder of `lower.cpp`), the self-test cases
(`src/viper/selftest_cases*.inc`). Scratch under `build/m4.6/s1/il-analyst/`. **Machine share: 1 verifier run.**
Builds through `flock build/m4.6/build.lock cmake --build build/cmake`. Role name for report and state files:
`il-analyst`. The edg-backend changes `encode.cpp`'s side of the same rule in parallel (its briefing:
`build/m4.6/s1/briefings/edg-backend-3.md` §2): the two checks must accept exactly the same shapes.

## 1. Confirm the premise (first; report it before you change anything)

Item 1's exception rests on two facts about the lowering (`src/vir/lower.cpp`): (i) a conversion whose target
integer type's range contains its operand's (a `char`, `signed char`, `unsigned char` or `short` read converted to
`int`) emits **no `conversion` row** (no obligation) wherever it stands, a quantifier's body in a loop invariant or a
`check` included; (ii) it lowers to the plain read (the same Viper term as the read itself). Show both with
file:line and with the Viper of a minimal program (`build/cerastes verify <file> --keep-vpr` through the
regeneration hook, `--cerastes_verify_selftest=silicon_timeout`): a two-class `cerastes_forall` over `int` arrays in
a loop invariant (accepted today) and the same over `char` arrays with today's refusal removed in a scratch copy of
the rule (or argue from the lowering code if that is simpler). If either fact is false, STOP and report: the record's
reason does not hold.

## 2. `check.cpp`'s twin

`forall_multi_class` (`src/vir/check.cpp` about 4653 to 4720; `loop_site`): the `Convert` case refuses "a
computation over the read of a class other than the first" for any conversion. Change exactly this: a `Convert`
whose target range contains its operand's range, over a plain element read of a later class, is not refused; every
other conversion and every unary operator keeps today's refusal. Use the same predicate the lowering uses to decide
that no `conversion` row is needed (name it), so the encoder's check, this check and the lowering agree.

## 3. Self-test cases

Add VIR self-test cases (the style of the existing `forall` cases in `src/viper/selftest_cases*.inc`): accepted, a
`char` and an `unsigned char` later class under a widening conversion in a loop invariant and in a `check`;
refused, a narrowing or sign-changing conversion of a later class's read there (each with today's text), and a
unary minus over it. Build, run the VIR self-test into `build/m4.6/s1/il-analyst/selftest` (old outputs identical;
new cases listed). Report as `il-analyst-report-1.md` (outcome first), and tell the orchestrator when your change is
in so the edg-backend's proof can run on one build with both.
