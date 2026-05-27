# 远程工作工具包

无需在远程服务器安装 Agent。仅靠 SSH、SSHFS 和非交互式 Shell 脚本，即可让 AI 编程助手在**本地**编写代码并触发**远程 Linux 服务器**上的执行。

## 工作原理

```
┌─────────────────────┐     SSHFS 挂载       ┌─────────────────────┐
│     本地机器          │ ◄────────────────► │     远程服务器        │
│                       │    文件同步          │                      │
│  AI Agent 编写脚本,   │                      │  脚本与项目代码       │
│  读取日志             │     SSH 执行        │  均存放于此           │
│                       │ ─────────────────► │                      │
│                       │    结果 + 日志       │                      │
└─────────────────────┘                      └─────────────────────┘
```

AI Agent 看到的本地目录（如 `Z:\root\remoteAITest`）实际上是远程服务器上的
`/root/remoteAITest`。Agent 可以在其中编写脚本、通过 SSH 触发执行，并读取生成的
日志文件——一切操作都通过文件系统完成。

## 快速开始

### 1. 前置条件

- **本地**: SSH 客户端、SSHFS 客户端（Windows 上需 WinFsp + SSHFS-Win）、PowerShell 7+
- **远程**: 一台可通过 SSH 访问的 Linux 服务器

### 2. 手动挂载远程目录

你需要在本地手动完成 SSHFS 挂载（本工具包不会自动执行此操作）：

```powershell
# Windows（以管理员身份运行 PowerShell）
net use Z: \\sshfs\root@<host>\root\remoteAITest

# Linux / macOS
sshfs root@<host>:/root/remoteAITest /mnt/remoteAITest
```

挂载后，本地 `Z:\root\remoteAITest`（或你指定的挂载点）将实时映射到远程服务器上的对应路径。确认可以正常读写文件后，即可继续。

### 3. 将本工具包作为子文件夹引入

将本仓库放置在实际工作项目内部：

```
你的项目/
├── AGENTS.md              # 见下方模板
├── src/                   # 你的项目代码
└── remote/                # ← 本工具包（remote-work-toolkit）
    ├── AGENTS.md
    ├── README.md
    ├── scripts/
    │   ├── run.sh
    │   └── test_env.sh
    ├── projects/
    ├── logs/
    └── outputs/
```

### 4. 验证是否正常工作

```bash
# 查看远程环境
ssh root@<host> -p <port> "bash /root/remoteAITest/scripts/run.sh test_env.sh"

# 构建并运行 C++ 验证测试
ssh root@<host> -p <port> "SSHFS_SYNC_WAIT=5 bash /root/remoteAITest/scripts/run.sh build_cpp.sh"
```

读取 `logs/` 中的日志，确认 C++ 测试通过。

## 工作流

| 步骤 | 操作 | 方向 |
|------|------|------|
| 1 | Agent 将 Bash 脚本写入 `scripts/` | 本地 → 远程（SSHFS） |
| 2 | `run.sh` 等待 SSHFS 同步完成（可配置等待时长） | — |
| 3 | 脚本在远程服务器上执行 | 通过 SSH |
| 4 | 输出写入 `logs/` 下带时间戳的日志文件 | 远程 → 本地（SSHFS） |
| 5 | Agent 读取日志文件 | 本地读取 |

## 目录结构

```
.
├── AGENTS.md           # AI 编码助手的操作手册
├── README.md           # 本文件
├── scripts/            # 用于远程执行的 Bash 脚本
│   └── run.sh          # 包装器：同步等待 → 执行 → 记录日志
├── projects/           # 用于远程构建/运行的源代码
│   └── cpp_test/       # C++20 CMake 验证项目
├── logs/               # 带时间戳的执行日志
└── outputs/            # 输出产物
```

## 针对你的项目进行配置

1. 将 `AGENTS.md` 中的 SSH 命令更新为你实际使用的服务器地址和端口
2. 如果你的 SSHFS 延迟较高，调整 `SSHFS_SYNC_WAIT`（默认 3 秒）
3. 如果你使用不同的远程根目录，更新所有 `/root/remoteAITest` 路径
4. 根据项目需求编写专属的构建/测试/部署脚本，放入 `scripts/`

### 父项目的 AGENTS.md 模板

在你的**父项目**中，`AGENTS.md` 应告知 Agent 使用本工具包：

```markdown
# 远程执行

本项目使用远程服务器进行构建和测试。远程工作工具包位于 `remote/` 子目录中，
完整工作流请参阅 `remote/AGENTS.md`。

**快速参考：**

- SSHFS 挂载: `Z:\root\remoteAITest` 映射到远程的 `/root/remoteAITest`
- SSH: `ssh root@<host> -p <port>`
- 执行脚本: 先将脚本写入 `remote/scripts/`，然后运行：
  ```
  ssh root@<host> -p <port> "bash /root/remoteAITest/scripts/run.sh <脚本名>.sh"
  ```
- 日志文件出现在 `remote/logs/` 中
- 写入文件后务必等待 3-5 秒，待 SSHFS 完成同步后再执行

**约束条件：**
- 脚本必须是非交互式的（无交互提示、无 TTY）
- 未经询问，不得运行 `apt install` 或任何会修改系统的命令
- 使用以 `/root/remoteAITest/` 开头的绝对路径
```

## 自定义

- **同步延迟**: 在 SSH 命令行中设置 `SSHFS_SYNC_WAIT` 环境变量
- **日志格式**: 编辑 `run.sh` 修改时间戳或日志命名规则
- **扩展工具**: 将新脚本写入 `scripts/` 即可立即使用

## 注意事项

**Git 操作必须在远程执行**：SSHFS 挂载目录通常不允许在本地直接执行 git 命令
（涉及文件权限问题）。请始终通过 SSH 在远程执行 git：

```bash
ssh root@<host> -p <port> "cd /root/remoteAITest && git add -A && git commit -m '说明'"
ssh root@<host> -p <port> "cd /root/remoteAITest && git push"
```

所有文件写入和日志读取仍然通过 SSHFS 在本地完成，只有 git 命令需要经 SSH 转发。
