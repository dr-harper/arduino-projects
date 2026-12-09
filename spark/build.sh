#!/usr/bin/env bash
# Build script for the Spark firmware.
# Usage:
#   ./build.sh                  # Compile only
#   ./build.sh --flash PORT     # Compile + flash over USB (first time), e.g. /dev/cu.usbmodem101
#   ./build.sh --upload         # Compile + OTA upload to spark.local
#   ./build.sh --upload IP      # Compile + OTA upload to a specific IP
# SPARK_OTA_PASS sets the OTA password: baked into the gitignored secrets.h at
# compile, sent on upload. Compiling needs it set, or secrets.h from an earlier
# build; uploading always needs it set.

set -euo pipefail
cd "$(dirname "$0")"

FQBN="esp32:esp32:nologo_esp32c3_super_mini"   # default partitions: 1.3MB app slots, OTA kept (Spark fills ~96%)
BIN="build/esp32.esp32.nologo_esp32c3_super_mini/spark.ino.bin"
DEFAULT_IP="${SPARK_IP:-spark.local}"
OTA_PASS="${SPARK_OTA_PASS:-}"

echo "==> Compressing HTML pages..."
python3 compress_html.py

if [[ -n "$OTA_PASS" ]]; then
    if [[ "$OTA_PASS" == *[\"\\]* ]]; then
        echo "==> SPARK_OTA_PASS can't contain \" or \\" >&2
        exit 1
    fi
    printf '#define OTA_PASS "%s"\n' "$OTA_PASS" > secrets.h
elif [[ ! -f secrets.h ]]; then
    echo "==> Set SPARK_OTA_PASS (the OTA password), e.g. SPARK_OTA_PASS=… ./build.sh" >&2
    exit 1
fi
if [[ "${1:-}" == "--upload" && -z "$OTA_PASS" ]]; then
    echo "==> --upload needs SPARK_OTA_PASS set to the password on the board" >&2
    exit 1
fi

echo "==> Compiling..."
arduino-cli compile --fqbn "$FQBN" . --export-binaries

case "${1:-}" in
    --flash)
        PORT="${2:?Give the serial port, e.g. ./build.sh --flash /dev/cu.usbmodem101}"
        echo "==> Flashing over USB on $PORT..."
        arduino-cli upload --fqbn "$FQBN" -p "$PORT" .
        ;;
    --upload)
        IP="${2:-$DEFAULT_IP}"
        echo "==> OTA uploading to $IP..."
        RESULT=$(curl -s -H "X-Spark-Password: $OTA_PASS" -F "firmware=@$BIN" "http://$IP/update")
        if [[ "$RESULT" == "Update OK" ]]; then
            echo "==> Upload OK, Spark is rebooting"
        else
            echo "==> Upload failed: $RESULT" >&2
            exit 1
        fi
        ;;
esac

echo "==> Done"
