#!/bin/bash
SCRIPT_NAME="${1:?Usage: run.sh <script_name> [args...]}"
SCRIPT_DIR="/root/remoteAITest/scripts"
LOG_DIR="/root/remoteAITest/logs"
mkdir -p "$LOG_DIR"

TIMESTAMP=$(date -u '+%Y%m%d_%H%M%S')
LOG_FILE="$LOG_DIR/${SCRIPT_NAME%.sh}_${TIMESTAMP}.log"
SYNC_WAIT="${SSHFS_SYNC_WAIT:-3}"

echo ">>> Waiting ${SYNC_WAIT}s for SSHFS sync..."
sleep "$SYNC_WAIT"

echo ">>> Running: $SCRIPT_DIR/$SCRIPT_NAME"
echo ">>> Logging to: $LOG_FILE"
echo

bash "$SCRIPT_DIR/$SCRIPT_NAME" 2>&1 | tee "$LOG_FILE"
EXIT_CODE=${PIPESTATUS[0]}

echo
echo ">>> Exit code: $EXIT_CODE"
echo ">>> Log saved to: $LOG_FILE"
exit $EXIT_CODE
