# edg-backend-F2, report 1 (hand-over to edg-backend-F3; details in S/edg-backend-F2-state.md)

## Outcome
The tip is NOT ready for the pin.  F = 9f40a6b41c, not pushed; the pin (IV) is not started.
- Re-read F3's blocking item (internal error on a member alias template with an array bound) is not fixed.  My last
  commit, 9f40a6b41c, uses the guard that the re-read says not to use.
- Six suites on c885d4b1c2: differences beyond half A's known ones are (a) ABORT lines, expected from the same scope
  lookup, not confirmed on a fixed build; (b) one clang test where an #embed of a device says "source file" for "embed
  file" (my null-device change); (c) gh-470 in the cp configuration, whose recorded outputs I did not remove.

## Done
- 32c4258f2a: the "unexpected reclaimed expression" abort; an operand with a lambda stays a type (test); ext_intf text.
- 0046 amended (63b0279891): only the null device is an empty header; the header test shows that a real header further
  along is not read; /dev/zero is an error.
- eff65bc7a3: a template instance's registered-attribute argument lost is_written_type, so C7 would have refused
  sizeof(T) in a contract of a function template; carried on the template parameter constant now (test).
- 0047 (2cf248d0f2, question 2036, its own branch and commit): only ENOENT, ENOTDIR and a directory are passed by.
- Bug files 0046 (corrected) and 0047 (new), committed by the orchestrator.
- 8da10ef706, ecc4d74ba0: expectations and recordings.
- Next main 89aeba1843 built against ecc4d74ba0 (cerastes and cerastes-fe).
- Upstream 6c9d69db9f `changes` suite: 0 differences.  0046's and 0047's `changes` suites are running.

## Deviations
- Branch 0046 was amended twice (not pushed), so that it stays one commit; F merges both amended forms.
- A safety check refused one command of mine (it edited a script whose text removes a path built from variables).  I
  wrote my own suite script without any removal instead.
- One suite start failed (CHECKOUT FAILED on a tree with recordings) and was found some minutes later.
- I stopped one of my own suite chains to restart it in another order (no container left behind).

## Not run
No prover, no `cerastes verify`.  The other ten configurations.  Counsel calls: none.
