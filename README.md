## Focus
Focus is a Linux-based productivity app inspired by Cold Turkey. Regain your focus and block distracting websites.

`𝐒𝐭𝐚𝐭𝐮𝐬: Early development (No build or installation available yet.)`

## Features
- **CLI** interface to create, edit, view and remove block rules and sessions.
- **Daemon** Server tracks and manages block session time.
- **Browser Extension** blocks browser activity for URLs in an active session group.

## Current Architecture 

```text
[CLI Interface] ------> [Database] <-------- [Native Messaging Host] <-------> [Browser Extension]
        ^                    ^
        |                    |
        | IPC                |
        |                    |
        v                    |
[Daemon Server] -------------+
```
| Component | Directory | Primary Language | Description |
|---|---|---|---|
| **CLI Interface** | `cli/` | C | Provides a command-line interface for users to manage blocking rules and sessions. |
| **IPC / Daemon** | `ipc/` | C | Handles inter-process communication and background daemon operations. |
| **Native Messaging Host** | `nmh/` | Python | Bridges the browser extension and local application through the Native Messaging API. |
| **Browser Extension** | `web/` | JavaScript | Enforces blocking rules within the browser. |
