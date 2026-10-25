#!/usr/bin/env bash
# Utilities / safety — Post-lab cleanup checklist
set -euo pipefail

cat << 'EOF'
========================================
  POST-LAB CLEANUP CHECKLIST
========================================
[ ] Stopped any listening services started for the exercise
[ ] Removed temporary files / evidence folders created in the lab
[ ] Restored VMs from snapshot (or documented permanent changes)
[ ] Confirmed lab network is still isolated (no accidental bridging)
[ ] Updated lab notebook with findings and lessons
[ ] Closed any browser sessions or tools left open

When every box is checked, the lab is ready for the next exercise.
========================================
EOF
