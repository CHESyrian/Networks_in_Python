#!/usr/bin/env bash
# Utilities / safety — Interactive authorization gate
# Forces an explicit confirmation before continuing a lab exercise.
set -euo pipefail

cat << 'EOF'
============================================================
  AUTHORIZATION CONFIRMATION
============================================================
This curriculum requires that every practical action is
performed only against systems you own or for which you
have explicit written permission.

You are about to run a tool that can send network probes
or collect host data.

Type exactly:   I HAVE AUTHORIZATION
and press Enter to continue. Anything else aborts.
============================================================
EOF

read -r answer
if [[ "$answer" != "I HAVE AUTHORIZATION" ]]; then
  echo "Aborted. No action taken."
  exit 1
fi

echo "[OK] Authorization acknowledged. Proceeding."
