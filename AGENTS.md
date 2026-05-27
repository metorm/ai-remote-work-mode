# 远程工作工具包 — AI Agent 操作手册

当前目录通过 SSHFS 挂载自远程服务器。Agent 在本地读写文件，SSHFS 自动同步至远程；
远程执行通过非交互式 SSH 命令触发脚本，并将结果写回日志文件。

## 目录结构

```
.
├── scripts/          # 用于远程执行的 Bash 脚本
│   └── run.sh        # 执行包装器（同步等待、时间戳、日志记录）
├── projects/         # 测试工程源代码（如 cpp_test/）
├── logs/             # 执行日志（远程写入，SSHFS 同步回来）
└── outputs/          # 输出产物
```

## 远程服务器

- **本地挂载点**: `Z:\root\remoteAITest`
- **远程路径**: `/root/remoteAITest`
- **SSH 命令**: `ssh root@<host> -p <port>`（由用户在父项目 AGENTS.md 中配置）

## 核心工作流

```
1. 编写脚本   →  scripts/task_foo.sh   （本地写，SSHFS 自动同步）
2. 远程执行   →  ssh ... "bash /root/remoteAITest/scripts/run.sh task_foo.sh"
3. 读取日志   →  logs/task_foo_YYYYMMDD_HHMMSS.log   （SSHFS 同步回来）
```

### 使用 run.sh

```bash
ssh root@<host> -p <port> "bash /root/remoteAITest/scripts/run.sh <脚本名>"
```

`run.sh` 所做的工作：
1. 等待 SSHFS 同步（默认 3 秒，可通过 `SSHFS_SYNC_WAIT` 环境变量调整）
2. 使用 `bash` 执行脚本，捕获 stdout/stderr
3. 将所有输出写入 `logs/` 下带时间戳的日志文件
4. 返回退出码

> **注意**: 写入文件后务必等待几秒再触发远程执行，以确保 SSHFS 完成同步。
> `run.sh` 已内置等待；若变更文件较大，可在 SSH 命令行传入 `SSHFS_SYNC_WAIT=5`。

## 脚本编写规范

- 脚本必须**非交互式**（不可使用 `read`、不可有交互提示）
- 使用 `#!/bin/bash` 以及 `set -euo pipefail`
- 使用以 `/root/remoteAITest/` 开头的**绝对路径**
- 将结果写入远程树内的 `logs/` 或 `outputs/` 目录，以便 SSHFS 同步回来
- 未经用户明确允许，**绝对不要**运行 `apt install` 或其他破坏性的系统命令

## 验证工具链

运行 C++ CMake 测试以验证工具链是否正常：

```bash
ssh root@<host> -p <port> "SSHFS_SYNC_WAIT=5 bash /root/remoteAITest/scripts/run.sh build_cpp.sh"
```

然后读取 `logs/build_cpp_*.log` 确认构建和测试输出均正常。

## 约束条件

- 远程服务器资源有限（执行 `test_env.sh` 查看具体配置）
- 仅支持非交互式执行——无 TTY，无交互提示
- 写入文件 → 等待同步 → 执行 → 等待日志同步 → 读取结果
- 未经询问，不得修改 SSH 配置、git 配置或系统软件包
- **Git 操作必须通过 SSH 在远程执行**：SSHFS 挂载目录不支持在本地执行 git 命令（通常因用户权限问题无法操作 `.git`）。所有 git 操作一律通过以下方式完成：
  ```bash
  ssh root@<host> -p <port> "cd /root/remoteAITest && git <子命令>"
  ```
- **避免触发交互模式的 Git 命令**：远程执行没有 TTY，任何可能进入交互模式的命令（如 `git pull` 产生合并冲突、`git rebase -i`、`git commit` 无 `-m` 参数等）都会导致挂起或失败。处理方式：
  - 优先使用非交互模式：`git pull --ff-only`、`git commit -m "说明"`
  - 执行前预判冲突：先用 `git fetch` + `git diff <branch>` 检查是否存在冲突
  - 若无法避免交互（如确实需要解决合并冲突），引导用户自行在远程终端处理，不要试图自动解决
