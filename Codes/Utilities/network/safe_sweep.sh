#!/usr/bin/env bash
# Utilities / network — Limited ping sweep inside a lab CIDR only
# Refuses to run outside a small set of common lab private ranges.
# Educational use only.
set -euo pipefail

CIDR="${1:-}"
if [[ -z "$CIDR" ]]; then
  echo "Usage: $0 <lab-cidr>"
  echo "Example: $0 192.168.56.0/24"
  echo
  echo "Allowed example ranges: 192.168.56.0/24, 10.0.0.0/24, 172.16.0.0/24"
  exit 1
fi

# Very conservative allow-list (host-only / small lab subnets)
case "$CIDR" in
  192.168.56.0/24|192.168.57.0/24|10.0.0.0/24|172.16.0.0/24|192.168.100.0/24)
    ;;
  *)
    echo "[BLOCKED] CIDR '$CIDR' is not in the built-in lab allow-list."
    echo "Edit the script only if you intentionally expand your lab boundary."
    exit 1
    ;;
esac

echo "=== Safe lab sweep: $CIDR ==="
echo "Date: $(date -Is)"
echo "Only ICMP echo requests; max 1 concurrent, short timeout."
echo

# Extract network and prefix length for a simple sequential sweep
# (avoids external tools; works for /24 only in this simple version)
if [[ "$CIDR" != */24 ]]; then
  echo "[!] This simple helper only supports /24 networks."
  exit 1
fi

BASE="${CIDR%.*}"   # e.g. 192.168.56
for i in $(seq 1 254); do
  ip="${BASE}.${i}"
  if ping -c 1 -W 1 "$ip" &>/dev/null; then
    echo "  [UP] $ip"
  fi
done

echo
echo "Sweep finished. Use only inside your authorized laboratory."
