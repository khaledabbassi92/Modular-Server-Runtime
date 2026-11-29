# Security model and limitations

This repository is a development prototype, not a hardened public-facing service.

## Current protections

- Plugin ABI uses a versioned C interface rather than C++ standard-library types across module boundaries.
- Command names are restricted to a small character set and a maximum length.
- Registry operations are synchronized.
- UDP payload buffer is bounded to 4095 bytes.

## Important limitations

- Native plugins execute inside the server process. They are fully trusted code; the ABI is not a sandbox.
- UDP is unauthenticated and unencrypted. Do not expose this server to untrusted networks.
- No user identity, role-based access control, replay protection, rate limiting, or audit trail is implemented.
- A plugin handler can block the request loop.
- Plugin initialization rollback removes registered command names, but native code may already have changed host state.
- The server currently uses a single UDP event loop, not a scalable worker pool.
- `shutdown` is intentionally a simple local-development command and must not be exposed publicly.

## Before production use

Add authenticated transport, authorization per command, rate limiting, bounded concurrent execution, process isolation for untrusted plugins, signed plugin packages, robust lifecycle hooks, fuzzing, sanitizers, and operational telemetry. Review the threat model before deployment.
