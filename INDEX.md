# Curriculum Index

Single map of the **Cybersecurity Education Curriculum** repository.  
Start here, then open `README.md` for study path, safety rules, and phase details.

**Authorized educational use only.** Practical work belongs in isolated labs you own or control.

---

## Repository layout

```
CyberSecuritySeries/
├── INDEX.md                 ← this file
├── README.md                ← study guide, safety, phases, codes, tools
├── LICENSE                  ← MIT + educational-use notice
│
├── Lessons/
│   ├── EN/                  ← English lessons
│   └── AR/                  ← Arabic lessons (parallel where present)
│
├── Codes/
│   ├── Python/              ← Phase-2 stages + Phase-3 track helpers
│   ├── Bash/                ← Phase-2 stages + Phase-3 track helpers
│   ├── PowerShell/          ← Windows host helpers (Stage 3)
│   ├── LowLevelProgramming/ ← Assembly + C lab code
│   └── Utilities/           ← safety, evidence, network, lab asserts
│
├── Tools/
│   ├── EN/                  ← tool reference (packet, host, recon, crypto, SOC, infra)
│   └── AR/                  ← Arabic parallel
│
└── Diagrams/                ← central Mermaid / SVG diagrams
    ├── 00_Curriculum/
    ├── 01_Foundations/
    ├── 02_Phase1_Concepts/
    ├── 03_Phase2_Lab/
    ├── 04_Phase3_Tracks/
    ├── 05_MITRE_ATTCK/
    ├── 06_Networking/
    └── 07_Defense_Operations/
```

---

## Lessons — content status

### English (`Lessons/EN/`)

| Module | Path | Status |
|--------|------|--------|
| Foundations (Phase-0) | `Foundations/` | Present |
| Phase-1 Conceptual | `Phase-1/` | Scaffold + `STATUS.md` (lessons pending) |
| Phase-2 Practical | `Phase-2/` | Scaffold + `STATUS.md` (lessons pending) |
| Phase-3 Tracks 1–5 | `Phase-3/` | Scaffold + `STATUS.md` (lessons pending) |
| NetworksInDepth | `NetworksInDepth/` | Scaffold + `STATUS.md` (lessons pending) |
| LinuxInDepth | `LinuxInDepth/` | Present |
| ComputerArchitectureInDepth | `ComputerArchitectureInDepth/` | Present |
| LowLevelProgramming | `LowLevelProgramming/` | Present (Assembly + C) |
| MITRE ATT&CK Enterprise | `MITRE-ATTCK-Enterprise/` | Partial (Recon populated; tactics 02–15 scaffolded) |

### Arabic (`Lessons/AR/`)

| Module | Path | Status |
|--------|------|--------|
| Foundations (Phase-0) | `Foundations/` | Present |
| Phase-1 Conceptual | `Phase-1/` | Present (full) |
| Phase-2 Practical | `Phase-2/` | Present (full) |
| Phase-3 Tracks 1–5 | `Phase-3/` | Present (full, all tracks + capstones) |
| NetworksInDepth | `NetworksInDepth/` | Present |
| LinuxInDepth | `LinuxInDepth/` | Present (core set) |
| ComputerArchitectureInDepth | `ComputerArchitectureInDepth/` | Present |
| LowLevelProgramming | `LowLevelProgramming/` | Scaffold + `STATUS.md` |
| MITRE ATT&CK Enterprise | `MITRE-ATTCK-Enterprise/` | Overview only |

Open any module’s `STATUS.md` (where present) for expected file lists and pointers to the parallel language.

---

## Quick links by role

| Goal | Start here |
|------|------------|
| Absolute beginner | `Lessons/*/Foundations/` then Phase-1 |
| Concepts only (no labs) | `Lessons/*/Phase-1/` |
| Hands-on intermediate | `Lessons/*/Phase-2/` + matching `Codes/` |
| Specialize | `Lessons/*/Phase-3/Track-*` |
| Linux depth | `Lessons/*/LinuxInDepth/` |
| Networks depth | `Lessons/*/NetworksInDepth/` |
| Architecture / low-level | `Lessons/EN/ComputerArchitectureInDepth/`, `Lessons/EN/LowLevelProgramming/` |
| ATT&CK reference | `Lessons/*/MITRE-ATTCK-Enterprise/` + `Diagrams/05_MITRE_ATTCK/` |
| Tool usage | `Tools/EN/` or `Tools/AR/` |
| Diagrams only | `Diagrams/00_index.md` |

---

## Codes map (lab only)

| Area | Paths |
|------|--------|
| Lab setup | `Codes/Bash/01_lab_setup/`, `Codes/Python/01_lab_setup/` |
| Linux security | `Codes/Bash/02_linux_security/`, `Codes/Python/02_linux_security/` |
| Windows | `Codes/PowerShell/03_windows_security/` |
| Network analysis | `Codes/Python/04_network_analysis/`, `Codes/Bash/04_network_analysis/` |
| Recon | `Codes/Bash/05_reconnaissance/`, `Codes/Python/05_reconnaissance/` |
| Vuln / web / crypto / detection / IR | `Codes/Python/06_` … `10_`, matching Bash folders |
| Track 1 Web | `Codes/Python/Track-1-Web/`, `Codes/Bash/Track-1-Web/` |
| Track 2 SOC | `Codes/Python/Track-2-SOC/`, `Codes/Bash/Track-2-SOC/` |
| Track 3 Infra | `Codes/Bash/Track-3-Infra/` (+ Python scaffold) |
| Track 4 Cloud | scaffold folders under Python/Bash |
| Track 5 Adversary | `Codes/Python/Track-5-Adversary/`, `Codes/Bash/Track-5-Adversary/` |
| Utilities | `Codes/Utilities/` (safety, evidence, network, lab) |
| Low-level | `Codes/LowLevelProgramming/` |

---

## Tools map

| File | Focus |
|------|--------|
| `Tools/*/00_tools_overview.md` | Index + safety |
| `01_packet_analysis_tools.md` | Wireshark, tshark, Scapy, tcpdump |
| `02_host_and_shell_tools.md` | Bash, PowerShell, host inspection |
| `03_recon_and_scan_tools.md` | Nmap, sockets (lab only) |
| `04_crypto_and_web_tools.md` | openssl, hashing, DevTools, proxies |
| `05_soc_and_detection_tools.md` | Logs, SIEM concepts, detection helpers |
| `06_infra_and_cloud_tools.md` | Baselines, segmentation, cloud lab habits |

---

## Safety (summary)

1. Only systems you own or have written permission to test.  
2. Prefer intentionally vulnerable platforms in an isolated lab.  
3. Never scan or attack the public Internet as part of this curriculum.  
4. Snapshot VMs before experiments; restore after.  
5. Phase-1 is conceptual — no attack recipes against real systems.  
6. When unsure of scope — stop.

Full rules: `README.md`.

---

**Last updated:** 2026-10-20
