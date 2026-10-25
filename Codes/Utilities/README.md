# Codes / Utilities

Reusable lab helpers that are **not** tied to a single Phase-2 stage or Phase-3 track.

Use these from any lesson. Keep stage-specific teaching demos under the numbered folders (`01_lab_setup`, `Track-2-SOC`, etc.).

**Authorized educational use only.** Every script assumes an isolated laboratory you own or control. Do not point these tools at systems without explicit permission.

---

## Layout

```
Utilities/
├── README.md                 ← this file
├── lab/                      ← environment & reachability checks
├── evidence/                 ← basic collection & timeline helpers
├── network/                  ← quick network views (lab scope)
├── output/                   ← formatting & logging helpers
└── safety/                   ← authorization & cleanup reminders
```

---

## Quick reference

| Path | Purpose |
|------|---------|
| `lab/check_connectivity.sh` | ICMP + common-port reachability for one lab host |
| `lab/check_ports.py` | Flexible TCP port check (Python) |
| `lab/snapshot_reminder.sh` | Pre-experiment safety checklist |
| `lab/assert_lab_only.py` | Refuse to run if target is outside allowed CIDRs |
| `evidence/collect_basic.sh` | Timestamped folder with process, sockets, logs |
| `evidence/timeline_template.py` | Print a simple IR timeline template |
| `evidence/hash_verify.py` | SHA-256 of one or more files (integrity) |
| `network/ports_diff.sh` | Compare two saved listening-port snapshots |
| `network/pcap_proto_summary.py` | Rough protocol counts from a lab PCAP (Scapy) |
| `network/safe_sweep.sh` | Limited ping sweep inside a lab CIDR only |
| `output/pretty_json.py` | Pretty-print JSON from stdin or file |
| `output/timestamped_log.py` | Append a line with UTC timestamp |
| `safety/confirm_authorization.sh` | Interactive “I have permission” gate |
| `safety/cleanup_reminder.sh` | Post-lab cleanup checklist |

---

## Safety rules (apply to every utility)

1. Work only against systems you own or have written authorization to test.
2. Prefer intentionally vulnerable training platforms in an isolated lab network.
3. Never scan or probe the public Internet as part of this curriculum.
4. Take VM snapshots before experiments; restore after.
5. If a script accepts a target IP/CIDR, keep it inside your lab range (e.g. `192.168.56.0/24`).

---

## Usage notes

- Most Bash scripts use `set -euo pipefail`.
- Python scripts use `argparse` and print a short safety reminder.
- Scripts that accept network targets should be combined with `lab/assert_lab_only.py` or an equivalent check when you extend them.
- Existing stage folders may still contain thin copies or notes that point here; prefer the Utilities versions for new work.

---

## Adding new utilities

1. Place the script in the most relevant subfolder.
2. Start with a clear header comment: purpose + “lab only / authorized use only”.
3. Keep the interface simple (few arguments, sensible defaults).
4. Update this README table.
5. Prefer pure standard library (or document any extra dependency such as Scapy).
