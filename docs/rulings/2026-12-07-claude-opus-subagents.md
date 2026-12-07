# Ruling 2026-12-07 — Claude integrator with up to 10 Claude Opus 5.5 subagents

**Decision (user, 2026-12-07):** the Codex `/goal` loop was paused after seq 28 so that no further Codex
weekly usage is spent. Work continues in a Claude session as integrator, using **at most 10 concurrent
subagents**, all `anthropic/claude-opus-5-5` at `xhigh` thinking. This supersedes the concurrency cap in
`2026-10-26-readability-then-100-and-port-direction.md` (8) and the model choice in
`2026-10-20-subagent-codex.md` for this period.

**Reviews:** each checkpoint still gets two independent reviewers, spawned as separate fresh agents
that are neither the integrator nor an author of the reviewed units, each sealing its record before
reading the other's; finalize keeps `--min-reviews 2`. With Codex paused, reviewers run on the same
Anthropic model family; records state `"family": "anthropic"`. Units authored earlier by OpenAI-family
workers and reviewed here are cross-family; units authored by Opus subagents are single-family, as
permitted by the conditional cross-family clause (`2026-10-17-reviewer-model-family.md`).

**Unchanged:** single-writer integrator, serialized heavy jobs, immutable records, frozen gates (v1.22).
