#!/usr/bin/env bash
# Utilities / network — Compare two saved listening-port snapshots
# Create snapshots with: ss -tuln | sort > baseline.txt
set -euo pipefail

A="${1:-}"
B="${2:-}"
if [[ -z "$A" || -z "$B" || ! -f "$A" || ! -f "$B" ]]; then
  echo "Usage: $0 baseline.txt current.txt"
  echo
  echo "Create snapshots with:"
  echo "  ss -tuln | sort > baseline.txt"
  echo "  # ... later ..."
  echo "  ss -tuln | sort > current.txt"
  echo "  $0 baseline.txt current.txt"
  exit 1
fi

echo "=== Only in current ($B) ==="
comm -13 <(sort -u "$A") <(sort -u "$B") || true
echo
echo "=== Only in baseline ($A) ==="
comm -23 <(sort -u "$A") <(sort -u "$B") || true
echo
echo "Tip: focus on unexpected new listeners during lab exercises."
