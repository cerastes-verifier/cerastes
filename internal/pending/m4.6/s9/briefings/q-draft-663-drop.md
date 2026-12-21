**NEVER SENT** (a draft for a case that did not arise: Audit P3 passed). The number 671 was later given to another question.

# Draft owner question (send only if the third read of 663's fix finds another wrong verification)

**Question 671: question 663's rule after three audit rounds.** Unsound as it stands (the third read found <finding>);
no option has a 15-minute default (each changes `expect:` lines or leaves a named hole).
- *The facts.* Rule P (decision 0037 item 12) refuses the reported hole (`r == (a == b)`) and every form the audits
  found, but three rounds each found a new way for one cell to be named twice (another spelling, an alias root, a
  re-pointed loaded pointer: Audit P's B1, Audit P2's B3). The forms that keep failing all reach a cell through a
  loaded pointer. Question 668's fix is committed separately.
- *Options.* (a) Refuse every place through a loaded pointer in a trusted contract: closes the class; flips
  `owning_field_bodiless_chain.c`, `not_invalidating_bodiless_chain.c` and its vacuity twin (the `not_invalidating`
  marker on a bodiless chain becomes refused). (b) Land rule P now with the residual named unsound and open (still
  strictly sounder than the tip, which has the original hole and every residual). (c) Carry 663 to session 10 uncommitted.
- *Recommendation:* (a).
