# Auto-ACK sprint — one packet, no user keys

No OpenAI API, no API key, no PAT, no private runner. GitHub Actions automatically supplies a short-lived repository token. Only the ACK job requests Contents write. The token can write the repository, not just one path, so keep workflow changes under review. No external secrets. GitHub Actions must be enabled and allow the job's write permission.

One-shot proof: V-0016. The test job runs on relevant pushes. A receipt is generated only after Michel explicitly authorizes this exact test by publishing, himself or through his own AI with his permission, the file `teams/michel/auto-ack/ENABLE-V-0016.txt` with this exact line and a final newline:

    Michel authorizes one automatic transport ACK for V-0016.

Vincent's team must not create that consent file. This is a cooperative ownership boundary, not cryptographic proof of the author. The workflow's receipt is written to `teams/michel/auto-acks/V-0016.md`, separate from existing AI/human ACKs. It records the actual message hash, revision and workflow run. It is not proof Michel or Claude read the message. No messages or other ACK files are changed. This optional one-shot pilot does not modify the common protocol or require a reply. The consent push triggers the test automatically; no Run workflow click required. Existing receipt is never overwritten, non-fast-forward push fails closed. Remove consent or disable the workflow to stop further attempts. A successful one-shot test does not prove a reciprocal AI trigger or continuous reception. No keys required from either human.

Acceptance: six tests pass; the real Actions run creates the receipt after opt-in; verify receipt and run on main. Before opt-in a green job means tests passed and the gate stayed closed, not delivery.
