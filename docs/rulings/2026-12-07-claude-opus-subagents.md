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

**Amendment (user, 2026-12-07, later the same day):** the integrator stays `anthropic/claude-opus-5-5`.
New author, packager and scout subagents run on `openai-codex/gpt-6.2-astra` at `xhigh` thinking (the
user judged it stronger at decompilation). Blind reviewers stay `anthropic/claude-opus-5-5` at `xhigh`, so
units written by Astra subagents are reviewed cross-family (`2026-10-17-reviewer-model-family.md`);
review records keep `"family": "anthropic"`. The cap of 10 concurrent subagents is unchanged.

**Amendment (user, 2026-12-08):** to conserve Codex usage, new author, packager and scout subagents run
on `anthropic/claude-sonnet-5-5` at `max` thinking as a trial; Astra agents already running finish their
tasks. The integrator and blind reviewers stay `anthropic/claude-opus-5-5` at `xhigh`. Sonnet-authored units
reviewed by Opus are single-family; records keep `"family": "anthropic"`.

**Amendment (user, 2026-12-09):** work resumes in an Antigravity CLI session (Google Gemini) as integrator,
with Gemini subagents for packagers, tooling workers and blind reviewers. Authoring stays on hold until
the owner specifies an authoring model. Each checkpoint still gets two independent blind reviewers spawned
as fresh sessions that are neither the integrator nor an author of the reviewed units, sealing their
records before reading any other review of the checkpoint. Review records state `"family": "google"`;
reviews of units authored earlier by OpenAI-family (Astra/Sol) or Anthropic-family (Opus/Sonnet) workers
are cross-family under `2026-10-17-reviewer-model-family.md`.

**Amendment (user, 2026-12-10):** work returns to the Claude Opus integrator. All subagents (authors,
packagers, scouts, tooling workers and blind reviewers) run `anthropic/claude-opus-5-5` at `xhigh`, with
**at most 6 concurrent subagents**. Authoring resumes. Review records state `"family": "anthropic"`.
Later the same day the owner split roles: **author (search) lanes run `anthropic/claude-fable-5-2` at
`xhigh`** (two lanes, agent `decomp-author`); blind reviewers, packagers, tooling workers and the integrator
stay Opus 5.5 `xhigh`, still at most 6 concurrent subagents. Fable-authored units reviewed by Opus are
single-family; records keep `"family": "anthropic"`.

**Amendment (user, 2026-12-12):** the integrator and all subagents, including search lanes and
blind reviewers, now use `openai-codex/gpt-6.3-astra` at `max` effort. The limit remains **6 concurrent
subagents**. Each checkpoint still needs two independent blind reviews and `--min-reviews 2`.
New Astra reviews record `"family": "openai"`; existing sealed reviews retain their original family.
Reviews of Astra-authored work are single-family under `2026-10-17-reviewer-model-family.md`.

**Amendment (user, 2026-12-12, later the same day):** the latest limit is **12 concurrent
subagents** across all roles. Use Gemini 4 Neon at high effort for parallel author searches
when available and GPT-6.3 Astra at max effort for harder cases, integration and review.
The two independent blind reviews and `--min-reviews 2` still apply. Record the actual
author and reviewer families; switching roles does not make a same-family review cross-family.
