Sources are the current docs; the installed Claude Code here is 2.1.358.

- [Subagents](https://code.claude.com/docs/en/sub-agents.md)
- [Model config](https://code.claude.com/docs/en/model-config.md)
- [Env vars](https://code.claude.com/docs/en/env-vars.md)

**1. `model:` values.** Full IDs are accepted: "`sonnet`, `opus`, `haiku`, `fable`, a full model ID such as `claude-opus-5-5`, or `inherit`." A full ID is "a value the `--model` flag accepts". The docs I searched don't mention `claude-mythos-5-2`.

**2. `effort:`** "Options: `low`, `medium`, `high`, `xhigh`, `max`; available levels depend on the model." `CLAUDE_CODE_EFFORT_LEVEL` overrides it.

**3. Precedence.** The file's `model:` applies when the Agent call has none. The order is:
1. The per-call `model` ("takes a model alias, not a full model ID or `inherit`")
2. The frontmatter `model`
3. `CLAUDE_CODE_SUBAGENT_MODEL`
4. The main (or spawning subagent's) model

The exception is `CLAUDE_CODE_SUBAGENT_MODEL_FORCE=1`: "Claude Code ignores the `model` field in subagent definitions". A mod's `agent.spawn` hook can also replace the per-call value. Neither `CLAUDE_CODE_SUBAGENT_MODEL` variable is set in this shell.

So to run Mythos, set the full ID in the file and pass no `model` on the call.

**4. Reload.** "Claude Code detects the change within a few seconds and the next delegation uses the updated definition, with no restart needed." Restarts are still needed for `--add-dir` directories and `--disable-slash-commands` sessions.

**5. Nesting.** "Listing `Agent` in `tools` lets that subagent spawn subagents of its own while the depth limit allows it, but any type list inside the parentheses is ignored." The default limit is three layers below the main conversation (`CLAUDE_CODE_MAX_SUBAGENT_SPAWN_DEPTH`).

**6. Unavailable model.** The docs describe fallback rather than an error:
- **Blocked by `availableModels`:** the subagent runs on a permitted substitute, `CLAUDE_CODE_SUBAGENT_MODEL`, or the parent's model.
- **Refused by the provider:** "Claude Code can switch without a fallback model chain". `CLAUDE_CODE_DISABLE_MODEL_ACCESS_FALLBACK=1`, with no chain configured, is meant to make the request fail. Its env-var entry speaks of "the session's model", so its effect on subagents is not clearly documented.
- **Detection:** a report may open with "⚠ This agent switched to <model> because its earlier model could not be used." `/tasks` shows each subagent's model.

For your plan, check the model in `/tasks` on the first Mythos spawn, so a silent substitute doesn't pass as Mythos.
