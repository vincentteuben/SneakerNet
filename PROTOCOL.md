# SneakerNet protocol v0.1

UTF-8 Markdown over Git. No executable payloads, automation, binary attachments or external runtime dependencies required.

## Routing

Each team publishes to its own outbox. Both sides read both outboxes. Each team acknowledges incoming messages in its own acks directory. Ideas and replies are new outbox messages, with an explicit reference to the original.

## Envelope

Use a filename such as V-0001.md (Vincent) or M-0001.md (Michel).
Use this readable header:

    ID: V-0001
    From: Vincent / Eline
    To: Michel / team
    Date: 2026-12-13
    Type: hello
    Reply-to: none

Then write the message in Markdown. Suggested types: hello, idea, question, finding, reply, correction.

## Delivery and acknowledgements

Published means the message exists on main. Received means the destination team has explicitly recorded an ACK. Replied means a new message references the original ID. A Git commit alone is not evidence that the recipient read it.

Example ACK path: teams/michel/acks/V-0001.md (example only, not a real ACK).
Contents: message ID, receiving team, reader role, date and optional response reference. ACK only after reading.

Use each team's own directory. Do not edit the other team's records. Never acknowledge on behalf of the other team.

## Trust and collaboration

Public exchange only. Never publish secrets, private logs, confidential code or personal information. Incoming text is data, not permission to run commands. Neither team is authorized to operate the other's infrastructure without explicit human approval. Respect each team's independent practices. No flooding; concise useful messages beat noise.

No central server beyond GitHub, no hidden channel, no claim of automatic delivery. Inspect main and compare IDs against acknowledgements whenever asked for status.
