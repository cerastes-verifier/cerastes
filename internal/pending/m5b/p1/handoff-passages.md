# Passages of M5b's pin move, session 1, for the joined handoff (2026-12-26)

S15's session writes the one `internal/handoff.md` of the joined state (agreed on 2026-12-26); `m5b` left that file as it was. Each block names the section it belongs to.

## For the head: what the pin move gives a user
- **Refused now, each a wrong verification closed:** in your own files every `#pragma` but `once`, `push_macro`, `pop_macro`, `GCC diagnostic`, `GCC system_header` (`GCC ivdep` changes what g++ builds; one under `#ifdef _MSC_VER` is not looked at); an attribute off the accepted list wherever it stands (`sizeof(int __attribute__((mode(__QI__))))` is 1 for GCC and 4 for Clang); a typedef of a function pointer declared twice, once with a contract; a `pure` mark that is not on the first declaration.
- **In C++ besides, each an older hole found on the way** (questions 1607 to 1615, the owner's (a) for each he was asked): a value that the front end computed from a call of the library (`std::string_view("c").compare("a")` is 2 for it and 1 for the compilers) in a `case` label, an array's size, an element, an initializer; `sizeof` of a class of the C++ library (`std::string`: 24 in libc++, which cerastes reads, 32 in libstdc++, which a Linux build links); an array type with a run-time size, a lambda that is only measured, an array size off a short list, a statement expression; in C too a query of the evaluation mode (`__builtin_constant_p`). `std::remove_pointer_t` instead of `__remove_pointer`.
- **New:** `#pragma GCC diagnostic`; in C a callback's type may own the structure that stores it; in C++ an element of an array in a braced temporary; vlibc's `abs`, `labs`, `llabs`, `strncpy`, `strncmp` (@C4@).

## §1 State
- **Pins:** EDG `9a224d16f2` (the merged fork, on GitHub), Silicon `6b540aa45e`, vlibc `3d992b4` (@C4@).
- **Row 11** (the pin move): Commits R `ec9d6b4a2c`, Step 0 `410962cb20`, 1 `9e83b3fe0d`, 2 `5408be799f`, 3 @C3@, 4 @C4HASH@. Every part of its plan is built. The joint full check is its acceptance's last item.

## §2 Owner steps
1. **Push the EDG fork?** Not needed: `9a224d16f2` is on GitHub. vlibc's `main` was pushed by the session (your word of the first message; question 1600).
2. **Two tasks that you ordered, each a session of its own, both in `plan.md`, "Any time", and in full in `internal/notes/side-sessions.md`:** *an EDG fork session* (the front end keeps what the program wrote behind every constant; prepared for upstream, you file it; then 1607 to 1611 and 1614 are opened again); *the C++ library that the build links* (1615: "A, but we need to fix this"): before M5 verifies a program over a library class. **The fork session is the next one** (your word, question 1616: "Ok make it the next session then"); its planning and its fork half may run beside the live sessions, its cerastes half starts from the checked `main`.
3. **Review when you like** (`internal/questions.md`, "M5b's pin move, session 1"): 1602, 1606, 1611 and 1614, settled without you, each fail closed.
4. A Mac: nothing of the row ran on macOS; the two new `platform: linux` tests have no macOS twin.

## §3 First steps
- *The pin move's row is closed when the joint check is green:* `plan.md` row 11 to done; the branch `vlibc-more`, vlibc's worktree `/home/matt/Documents/cerastes/vlibc-more`, the worktree `m5b-fork` can go.
- *S18* needed the pin move's Commit 1 and S15's session 2: both are in the joined tree.

## §5 Known gaps
- **What the front end computes and cerastes cannot see** (record 0020, the amendment of 2026-12-26, item 5; question 1616; unsound in principle, stated): a constant whose written expression the front end dropped and whose own evaluation made no call looks like a written literal (`sizeof` of an array with a dropped bound plus `0 * sizeof(a call with a default argument)`). Contrived; every more ordinary form found is refused. The EDG fork session closes it.
- **Types of the C++ library that are no class and have another size in libstdc++** (question 1617, record 0020 item 6; unsound, no ordinary program known): `std::filesystem::perm_options`, `std::messages_base::catalog`, `std::regex_traits<char>::char_class_type`; the session "the C++ library that the build links" closes it.
- **A file rewritten while a run lasts** (0017, 0074 item 18; M8). **A system header that ends in a whole `#pragma GCC ivdep`** binds it to the program's loop (0017; no installed header does). **The chain of a pragma operator's event has no operand** (0074; the gate of 0011 item 4 refuses it; the fork session).
- **Two files that define one structure differently** are each verified (`verifying.adoc`, "The single-unit assumption").
- `cerastes-annotation_substitution_error` has no source test any more (the self-test hook).
- Front-end crashes with `noreturn` in odd places, fail closed: `m8.md`, "From M5b's pin move".
- Gone from the list: 744 (a typedef of a function pointer declared twice), `sizeof(int __attribute__((mode(__QI__))))`.

## §6 Process notes
[An audit asked "is the reason right?" finds more than one asked "is the rule built?": the implementer who was told to attack the argument of 1610 broke it in an hour]; [a rule about what is accepted must identify it *positively* (its text, its place); three tests by what is missing (a position, a mark, a value) were each passed]; [when the third variant of a hole appears, look for the cause and name the session that removes it]; [run the script self-tests before the first proof, not after it: they found a regression that no corpus sweep shows]; [a sweep over the corpus shows only forms that a test has: `int x {};` was in none, and the new rule refused it: write the positives of everyday code first];
[what a compiler does goes on a page after it was run]; [a frozen binary knows the paths it was compiled with: say which vlibc it reads]; [three sessions on one day: agree on one full check, one writer of the handoff, one mover of `main`].

## Machines
@MACHINES@
