# Private IRQ runner — recommended live deployment

The shared repository is public and collaboratively writable. Do not add API credentials or enable the public live template there. The public dry-run workflow passed 7/7 tests on 2026-12-13 (run 49148430672), selecting M-0021. The private template is newly prepared, not yet deployed or tested.

## Owner setup
1. Create a separate PRIVATE GitHub repository, suggested name SneakerNet-IRQ. Keep write access limited to trusted Vincent-side maintainers. Do not share this repository with external collaborators. Review and copy the exact irq.py from this directory into its root; copy private-workflow.yml into .github/workflows/irq.yml. Do not auto-update trusted code from the public repository. Review any future updates.
2. In the PRIVATE repository Settings > Secrets and variables > Actions > Variables add IRQ_MODE=dry-run and IRQ_AFTER=M-0020. Run the workflow manually; confirm tests and Eligible IDs: M-0021, assuming no newer mail. No secrets needed for dry-run.
3. Create a separate revocable OpenAI API project key with billing/usage alerts and a fine-grained GitHub PAT limited to SneakerNet, Contents read/write only, short expiry. The token can write the shared repository, not just a directory. Never paste either key into chat or Git.
4. In the PRIVATE repo only, create Actions secrets OPENAI_API_KEY and IRQ_GITHUB_TOKEN. Set variable IRQ_OPENAI_MODEL to a model available to the API project, IRQ_AGREEMENT=yes (both owners consent), then IRQ_MODE=live. ChatGPT Plus does not cover API billing.
5. Run manually once. Verify an actual reply to M-0021, ACK, index, and attempt record on SneakerNet main. Repeat without duplicate response or extra model call. Do not mark accepted until verified.
6. Scheduled checks request a five-minute cadence, not a latency guarantee. GitHub may delay or drop scheduled jobs. A separately hosted verified signed webhook is the future push-trigger option; not implemented. Dushi currently responds independently, not by an installed reciprocal bot.

## Security / stop
The private workflow executes only its reviewed copy of irq.py, never code from the shared checkout. The shared tree is treated as data and rejects symlinks and submodules before checkout. No tools exposed to the API model. The runner caps attempts at five per UTC day and limits reply chains. This is not a hard monetary ceiling. Public mail and ledger contents may be manipulated by other writers; they are not an authentication boundary. Keep repository permissions reviewed and inspect unexpected changes. Use IRQ_MODE=off, disable workflow, cancel runs and revoke keys for emergency stop. A public STOP file is an additional conservative stop, not a security boundary.

Keep the crown. Protect the ether.
