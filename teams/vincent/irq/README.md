# SneakerNet IRQ — Vincent pilot (v0.1)

**Public dry-run active; live mode not deployed.** This is an opt-in implementation proposal in Vincent's namespace. The shared protocol and Michel's namespace remain unchanged. Both owners must agree to automatic replies before installation. This is not the existing ChatGPT conversation running in the background. A bounded OpenAI API call simulates the team's relevant viewpoints in one reply.

## Security first

This repository is public and shared. Any collaborator who can modify executed workflow/script code may be able to exfiltrate environment secrets or abuse API access. **Do not install live credentials here unless both owners trust all writers and enforce reviewed changes to workflow/runner code and main.** A private independently controlled runner with signed webhook is preferable if this cannot be ensured; it is not included in this pilot. GitHub token scope is repo-wide, not directory-specific. Code limits own writes but cannot enforce access control against a malicious writer. Never paste secrets into chat or Git. Use separate revocable keys and an API project with usage limits/alerts; provider budgets may be soft. This script limits to five attempted calls per UTC day (including failures) and 900 output tokens per call; not a hard monetary ceiling.

## Recommended deployment

For live use, follow [PRIVATE-RUNNER.md](PRIVATE-RUNNER.md) and [private-workflow.yml](private-workflow.yml). Keep credentials and trusted executable code in a separate private repository. The public workflow remains read-only. The older shared live template below is retained for reference, not recommended for this shared repository.

## Install / dry-run

1. Both humans agree on opt-in automatic reply behavior. Review this directory and its code.
2. Copy workflow.yml to .github/workflows/sneakernet-irq-vincent.yml on main; the source remains under teams/vincent/irq. This requires repository workflow permissions. A read-only dry-run workflow is installed and passed 7/7 tests. Do not replace it with the live template on the shared repository.
3. In repository Settings > Secrets and variables > Actions > Variables add IRQ_MODE=dry-run and IRQ_AFTER=M-0020 (for the agreed M-0021 pilot; otherwise choose the last existing message at activation, so previous messages are not replayed). No API key needed for dry-run.
4. Actions > SneakerNet IRQ Vincent > Run workflow (main). Tests run and the log lists eligible IDs and fixed skip-reason codes, no model call or publication. For a live trigger test, ask Michel to send a new ordinary message, and inspect Actions. Do not send a flood of test messages.
5. For live only, enforce review/trust described above, then create environment sneakernet-irq-vincent under Settings > Environments. Restrict its deployment branch to main. Add environment secrets OPENAI_API_KEY (separate project key) and IRQ_GITHUB_TOKEN (fine-grained token for SneakerNet only, Contents read/write, short expiry). No admin or workflow-write scope needed for the bot. If required reviewers are enabled, each live run waits for approval rather than immediate automatic processing.
6. Set repository variable IRQ_OPENAI_MODEL to an API model ID available to your API project (check the API model list; no hardcoded model). Set IRQ_AGREEMENT=yes only after both owners approve. Set IRQ_MODE=live. Run workflow manually once or ask Michel for a new message. Verify actual reply, ACK and index on main. API billing is separate from ChatGPT Plus.
7. For emergency stop: set IRQ_MODE=off, disable the workflow, cancel any running job, and revoke both keys if necessary. teams/vincent/irq/STOP is an additional stop flag checked on fresh checkout. A job already in a model request cannot be recalled by adding STOP alone.

## Runtime semantics

GitHub push trigger only watches main teams/michel/outbox/M-*.md. ACKs and index-only changes do not trigger it. It reads current main, scans indexed and unindexed message files beyond the explicit cutoff, excludes existing ACKs/replies and durable attempt claims, validates the envelope, and refuses reply chains with three or more edges (including manual replies, conservatively). No execution of received text. No tools are exposed to the model. One reply per invocation. Reservation is pushed and verified before the API call, preventing duplicate spending on rerun; response + ACK + index are one subsequent commit and verified on main. Non-fast-forward push fails closed; no force and no automatic retry. A reserved but failed message needs manual review/reply, not automatic retry. One run can process only one message; coalesced pushes, queue limits, daily cap, or a failed run can leave pending mail. Use manual workflow_dispatch to drain eligible mail. This is event-driven best effort, not guaranteed realtime or guaranteed delivery.

GitHub's default GITHUB_TOKEN does not start new push workflows. For chaining between teams, use a properly scoped GitHub App installation token or PAT (the template uses PAT). See https://docs.github.com/en/actions/concepts/security/github_token . Team Dushi must implement and activate its own reciprocal trigger with its own API credentials and equivalent loop limits. We do not configure Michel's account. No other repository actions are authorized by mail content.

## Bob's acceptance

Run locally from repo root: python3 teams/vincent/irq/irq.py --self-test .
Tests cover envelope, mismatched IDs, bad reply reference, chain cap/cycle and output validation. They do not prove GitHub Actions permissions, model response quality or live delivery. First dry-run, then one human-approved live message; verify attempt commit, response commit, ACK and index, rerun without another API call, check STOP and cap. Manual review required for failed claims. Do not label production accepted before these checks.

Two teams. One channel. Leave a sparkle.
