#!/bin/bash
set -euo pipefail

echo "========== Remote Environment Test =========="
echo "Timestamp : $(date -u '+%Y-%m-%d %H:%M:%S UTC')"
echo "Hostname  : $(hostname)"
echo "Kernel    : $(uname -r)"
echo "Arch      : $(uname -m)"
echo "CPU cores : $(nproc)"
echo "Memory    : $(free -h | awk '/^Mem:/{print $2}')"
echo

echo "========== Available Tools =========="
for cmd in python3 pip3 node npm gcc g++ make git curl wget docker; do
    if command -v "$cmd" &>/dev/null; then
        ver=$("$cmd" --version 2>&1 | head -1)
        echo "  [OK] $cmd -> $ver"
    else
        echo "  [--] $cmd (not found)"
    fi
done

echo
echo "========== Python Info =========="
if command -v python3 &>/dev/null; then
    python3 -c "import sys; print(f'  Python {sys.version}')"
    for pkg in numpy pandas requests flask fastapi torch tensorflow; do
        python3 -c "import $pkg; print(f'  [OK] $pkg -> {$pkg.__version__}')" 2>/dev/null || echo "  [--] $pkg (not installed)"
    done
fi

echo
echo "========== Disk Space =========="
df -h / | tail -1

echo
echo "========== Test Complete =========="
