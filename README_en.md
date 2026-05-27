# Remote Work Toolkit

Enable AI coding assistants to write code **locally** and trigger execution on a
**remote Linux server** — without installing any agent on the remote. Just SSH,
SSHFS, and non-interactive shell scripts.

## How It Works

```
┌─────────────────────┐    SSHFS mount        ┌─────────────────────┐
│    Local Machine     │ ◄──────────────────► │    Remote Server     │
│                       │    file sync          │                      │
│  AI agent writes      │                      │  scripts & projects  │
│  scripts, reads logs  │    SSH exec          │  live here           │
│                       │ ──────────────────► │                      │
│                       │    results + logs     │                      │
└─────────────────────┘                      └─────────────────────┘
```

The directory the AI agent sees locally (e.g. `Z:\root\remoteAITest`) is actually
`/root/remoteAITest` on the remote server. The agent writes scripts into it,
triggers execution via SSH, and reads the resulting log files — everything happens
through the filesystem.

## Quick Start

### 1. Prerequisites

- **Local**: SSH client, SSHFS client (WinFsp + SSHFS-Win on Windows), PowerShell 7+
- **Remote**: A Linux server accessible via SSH

### 2. Mount the Remote Directory Manually

You must perform the SSHFS mount yourself — this toolkit does not automate it:

```powershell
# Windows (PowerShell as Administrator)
net use Z: \\sshfs\root@<host>\root\remoteAITest

# Linux / macOS
sshfs root@<host>:/root/remoteAITest /mnt/remoteAITest
```

After mounting, `Z:\root\remoteAITest` (or your chosen mount point) is linked to the
remote path in real time. Confirm read/write access, then proceed.

### 3. Add This Toolkit as a Subfolder

Place this repository inside your actual work project:

```
your-project/
├── AGENTS.md              # See template below
├── src/                   # Your project code
└── remote/                # ← This toolkit
    ├── AGENTS.md
    ├── README.md
    ├── scripts/
    │   ├── run.sh
    │   └── test_env.sh
    ├── projects/
    ├── logs/
    └── outputs/
```

### 4. Verify Everything Works

```bash
# Check the remote environment
ssh root@<host> -p <port> "bash /root/remoteAITest/scripts/run.sh test_env.sh"

# Build and run the C++ verification test
ssh root@<host> -p <port> "SSHFS_SYNC_WAIT=5 bash /root/remoteAITest/scripts/run.sh build_cpp.sh"
```

Read the logs in `logs/` and confirm the C++ test passes.

## Workflow

| Step | Action | Direction |
|------|--------|-----------|
| 1 | Agent writes a bash script to `scripts/` | local → remote (SSHFS) |
| 2 | `run.sh` waits for SSHFS sync (configurable delay) | — |
| 3 | Script executes on the remote server | via SSH |
| 4 | Output is captured to a timestamped log in `logs/` | remote → local (SSHFS) |
| 5 | Agent reads the log file | local read |

## Directory Layout

```
.
├── AGENTS.md           # Instructions for AI coding agents
├── README.md           # This file (Chinese)
├── scripts/            # Bash scripts for remote execution
│   └── run.sh          # Wrapper: sync wait → execute → log
├── projects/           # Source code for remote build/run
│   └── cpp_test/       # C++20 CMake verification project
├── logs/               # Timestamped execution logs
└── outputs/            # Output artifacts
```

## Configuring for Your Project

1. Update the SSH command in `AGENTS.md` with your server address and port
2. Adjust `SSHFS_SYNC_WAIT` (default 3s) if your SSHFS has higher latency
3. Update all `/root/remoteAITest` paths if you use a different remote root
4. Write project-specific build/test/deploy scripts into `scripts/`

### Template for Your Parent Project's AGENTS.md

In your **parent project**, the `AGENTS.md` should instruct the agent to use this toolkit:

```markdown
# Remote Execution

This project uses a remote server for build and test. The remote work toolkit is in the
`remote/` subdirectory — see `remote/AGENTS.md` for the full workflow.

**Quick reference:**

- SSH: `ssh root@<host> -p <port>`
- To run a script: write to `remote/scripts/`, then:
  ```
  ssh root@<host> -p <port> "bash /root/remoteAITest/scripts/run.sh <script>.sh"
  ```
- Logs appear in `remote/logs/`
- Always wait 3-5 seconds after writing files before executing, to allow SSHFS sync

**Constraints:**
- Scripts must be non-interactive (no prompts, no TTY)
- Never run `apt install` or system-modifying commands without asking
- Use absolute paths starting with `/root/remoteAITest/`
```

## Customization

- **Sync delay**: Set `SSHFS_SYNC_WAIT` on the SSH command line
- **Log format**: Edit `run.sh` to change the timestamp/log naming convention
- **Adding tools**: Write new scripts to `scripts/` — they become available immediately

## Important Notes

**Git operations must run on the remote**: SSHFS mounts typically disallow local git
commands due to file permission issues. Always execute git remotely via SSH:

```bash
ssh root@<host> -p <port> "cd /root/remoteAITest && git add -A && git commit -m 'message'"
ssh root@<host> -p <port> "cd /root/remoteAITest && git push"
```

All file writes and log reads still happen locally through SSHFS — only git commands
need to be forwarded through SSH.
