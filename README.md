# Cybersecurity Education Curriculum

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Language](https://img.shields.io/badge/Languages-EN%20%7C%20AR-blue.svg)](Lessons/)
[![Level](https://img.shields.io/badge/Level-Beginner%20→%20Intermediate-brightgreen.svg)](#course-structure)
[![Status](https://img.shields.io/badge/Core%20path-Complete-success.svg)](#content-status)
[![Lab](https://img.shields.io/badge/Lab-Authorized%20only-critical.svg)](#safety-rules-non-negotiable)
[![Markdown](https://img.shields.io/badge/Format-Markdown%20%2B%20Mermaid-informational.svg)](Diagrams/)

**Bilingual (English + Arabic) · Beginner → Intermediate · Lab-first · Authorized use only**

A progressive, self-paced cybersecurity course that takes you from absolute beginner to intermediate specialized tracks. Lessons, lab scripts, tool guides, and diagrams are organized so you can study in **English** or **Arabic**.

> **Authorized educational use only.** Practical exercises target isolated laboratory environments you own or control. Do not scan, probe, or attack systems without explicit written authorization.

**Map of the repo:** [`INDEX.md`](INDEX.md) · **Diagrams:** [`Diagrams/00_index.md`](Diagrams/00_index.md)

---

## Screenshots & previews

### Curriculum path (Phase 0 → 3)

```mermaid
flowchart LR
    P0[Phase 0<br/>Foundations] --> P1[Phase 1<br/>Conceptual]
    P1 --> P2[Phase 2<br/>Practical Lab]
    P2 --> P3[Phase 3<br/>Specialized Tracks]
    P3 --> T1[Web]
    P3 --> T2[SOC]
    P3 --> T3[Infra]
    P3 --> T4[Cloud]
    P3 --> T5[Adversary]
```

### Isolated lab topology (Phase-2+)

```mermaid
flowchart TB
    subgraph Host["Host Machine"]
        HYP[Hypervisor<br/>VirtualBox / VMware / KVM]
    end
    subgraph LAB["Isolated Lab Network · e.g. 192.168.56.0/24"]
        ATT[Attacker VM]
        TGT1[Target · vulnerable]
        TGT2[Target · DVWA / Juice Shop]
        LOG[Optional Log / SIEM]
    end
    HYP --> ATT & TGT1 & TGT2 & LOG
    ATT -.->|authorized only| TGT1 & TGT2
```

### Core concept · CIA triad

```mermaid
flowchart TB
    CIA((CIA Triad))
    CIA --> C[Confidentiality]
    CIA --> I[Integrity]
    CIA --> A[Availability]
```

### Sample lesson diagrams (architecture deep module)

<p align="center">
  <img src="assets/screenshots/abstraction-layers.png" alt="Abstraction layers" width="420"/>
  <img src="assets/screenshots/memory-hierarchy.png" alt="Memory hierarchy" width="420"/>
</p>

<p align="center">
  <img src="assets/screenshots/logic-gates.png" alt="Logic gates" width="480"/>
</p>

### MITRE ATT&CK Enterprise matrix (reference)

<p align="center">
  <img src="assets/screenshots/mitre-attack-enterprise.svg" alt="MITRE ATT&CK Enterprise matrix" width="900"/>
</p>

More diagrams: [`Diagrams/`](Diagrams/) (Mermaid + SVG) · hardware photos under `Lessons/EN/ComputerArchitectureInDepth/hardware/`.

---

## About this course

This curriculum is designed for people who want a clear path into cybersecurity without jumping straight into tools or exploits.

| You will learn | You will practice |
|----------------|-------------------|
| Core security concepts (CIA, risk, access control, crypto) | Building a safe home lab |
| How networks and hosts actually work | Host inspection (Linux / Windows) |
| Ethics, law, and professional boundaries | Packet analysis and authorized recon |
| High-level attack & defense thinking | Logging, detection, and basic IR |
| Role-oriented skills in Phase-3 tracks | Capstone reports per track |

**What this is not:** a dump of attack recipes against the public Internet, a certification dump, or a substitute for official vendor training.

**Who it is for**

- Absolute beginners (start at Foundations / Phase-0)
- Students moving from theory into a controlled lab
- Arabic or English speakers who prefer studying in their language
- Anyone who wants structured paths toward web security, SOC, infrastructure, cloud, or purple-team basics

---

## Course structure

```text
Phase-0  Foundations          → computers, OS, networking, cyber basics, red/blue
Phase-1  Conceptual           → CIA, risk, access control, crypto, ethics, pentest process
Phase-2  Practical lab        → lab setup → host → packets → recon → web → crypto → detection → IR
Phase-3  Specialized tracks   → choose one (or more) role path + capstone
```

### Phases at a glance

| Phase | Level | Focus | Hands-on? |
|-------|--------|--------|-----------|
| **0 · Foundations** | Absolute beginner | Computer basics, Linux/Windows, networking, cyber intro | Light |
| **1 · Conceptual** | Beginner | CIA, risk, networking, identity, crypto, attack surfaces, ethics, pentest methodology | **Theory only** |
| **2 · Practical** | Intermediate | Lab setup, host inspection, packets, authorized recon, vuln concepts, web, crypto practice, detection, IR, capstone | Yes (lab) |
| **3 · Specialized** | Intermediate → role | Five tracks (Web, SOC, Infra, Cloud, Adversary sim) | Yes (lab) |

### Phase-3 tracks

| Track | Folder | Outcome |
|-------|--------|---------|
| 1 · Web Application Security | `Track-1-Web-Application-Security/` | Capstone report |
| 2 · SOC / Detection Engineering | `Track-2-SOC-Detection-Engineering/` | Detection pack |
| 3 · Network & Infrastructure Defense | `Track-3-Network-Infrastructure-Defense/` | Defended lab |
| 4 · Cloud Security Fundamentals | `Track-4-Cloud-Security-Fundamentals/` | Cloud baseline checklist |
| 5 · Adversary Simulation Basics | `Track-5-Adversary-Simulation-Basics/` | Purple-team report |

### Deep modules (optional)

| Module | Path | Notes |
|--------|------|--------|
| Linux in depth | `Lessons/*/LinuxInDepth/` | Commands, privileges, labs |
| Networks in depth | `Lessons/*/NetworksInDepth/` | OSI, protocols, sessions, traffic |
| Computer architecture | `Lessons/*/ComputerArchitectureInDepth/` | Logic → CPU → memory → OS topics |
| Low-level programming | `Lessons/*/LowLevelProgramming/` | Assembly + C |
| MITRE ATT&CK Enterprise | `Lessons/*/MITRE-ATTCK-Enterprise/` | Tactic / technique reference |

---

## How to study

1. **Pick a language** — `Lessons/EN/` or `Lessons/AR/`. Prefer the one you learn in; the other is available for reference.
2. **Start where you are**
   - New to computers / OS / networking → **Phase-0** (`Foundations/`)
   - Comfortable with basics → **Phase-1** in order
3. **Build a lab before Phase-2** — isolated VMs, snapshots, no production systems.
4. **Complete Phase-2 stages in order** — each stage has objectives, safety notes, exercises, and a self-check.
5. **Choose a Phase-3 track** — finish its stages and the track capstone.
6. **Use codes only in the lab** — see [Usage](#usage) below.
7. **Optional depth** — Linux, Networks, Architecture, Low-Level Programming, MITRE ATT&CK after or alongside the core path.

Each phase/track overview includes a **self-check / review checklist**. Use it before moving on.

**Suggested pace:** one stage at a time; take notes on new terms; re-read safety checkpoints before any practical work.

---

## Usage

### Clone / browse

```bash
git clone <this-repo-url>
cd CyberSecuritySeries
```

Open lessons in any Markdown viewer (GitHub, VS Code, Obsidian, etc.). Mermaid diagrams render on GitHub and most modern editors.

### Lab scripts

Scripts live under `Codes/` (Python, Bash, PowerShell). They are **educational and lab-only**.

```bash
# Examples — replace with YOUR lab host only
python3 Codes/Python/Track-1-Web/check_security_headers.py http://192.168.56.10/
python3 Codes/Python/Track-2-SOC/detection_threshold_demo.py
./Codes/Bash/05_reconnaissance/safe_lab_nmap.sh 192.168.56.10
```

| Stage / track | Where to look |
|---------------|----------------|
| Lab setup | `Codes/Bash/01_lab_setup/`, `Codes/Python/01_lab_setup/` |
| Linux / Windows | `Codes/Bash/02_*`, `Codes/PowerShell/03_*` |
| Network analysis | `Codes/Python/04_network_analysis/`, `Codes/Bash/04_*` |
| Recon | `Codes/Bash/05_reconnaissance/`, `Codes/Python/05_*` |
| Tracks 1–5 | `Codes/Python/Track-*`, `Codes/Bash/Track-*` |
| Shared helpers | `Codes/Utilities/` |

### Tools reference

| Guide | Path |
|-------|------|
| Overview + safety | `Tools/EN/00_tools_overview.md` (or `Tools/AR/`) |
| Packet analysis | `Tools/*/01_packet_analysis_tools.md` |
| Host & shell | `Tools/*/02_host_and_shell_tools.md` |
| Recon (lab only) | `Tools/*/03_recon_and_scan_tools.md` |
| Crypto & web | `Tools/*/04_crypto_and_web_tools.md` |
| SOC & detection | `Tools/*/05_soc_and_detection_tools.md` |
| Infra & cloud | `Tools/*/06_infra_and_cloud_tools.md` |

### Diagrams

Central Mermaid/SVG set: [`Diagrams/00_index.md`](Diagrams/00_index.md)  
(curriculum path, CIA, lab topology, IR lifecycle, ATT&CK, defense-in-depth, SOC pipeline, …)

---

## Repository layout

```text
.
├── INDEX.md              # Master map + content status
├── README.md             # This file
├── LICENSE               # MIT + educational-use notice
│
├── Lessons/
│   ├── EN/               # English (Phases 0–3 + deep modules)
│   └── AR/               # Arabic parallel
│
├── Codes/
│   ├── Python/           # Phase-2 stages + track helpers
│   ├── Bash/
│   ├── PowerShell/       # Windows host helpers
│   ├── LowLevelProgramming/
│   └── Utilities/        # Safety, evidence, network, lab asserts
│
├── Tools/
│   ├── EN/
│   └── AR/
│
└── Diagrams/             # Shared Mermaid / SVG diagrams
```

---

## Safety rules (non-negotiable)

1. Practical work **only** against systems you own or have **written** permission to test.
2. Prefer intentionally vulnerable training platforms in an **isolated** lab.
3. **Never** scan or attack the public Internet as part of this curriculum.
4. Take VM **snapshots** before experiments; restore after.
5. Phase-1 is **conceptual** — no actionable attack steps against real systems.
6. When unsure of scope — **stop**.

---

## Content status

| Area | English | Arabic |
|------|---------|--------|
| Foundations → Phase-3 | **Complete** | **Complete** |
| NetworksInDepth | **Complete** | **Complete** |
| LinuxInDepth | **Complete** | Present |
| ComputerArchitectureInDepth | **Complete** | **Complete** |
| LowLevelProgramming | **Complete** | Scaffold |
| MITRE ATT&CK | Partial (Recon + scaffolds) | Overview |
| Codes / Tools / Diagrams | Present | Tools AR present |

Core path **Phase-0 → Phase-3** is complete in both languages.

---

## External resources

Use these **official** sources alongside the lessons. Prefer primary documentation over random blogs.

### Standards & frameworks

| Resource | Link | Use for |
|----------|------|---------|
| **NIST Cybersecurity Framework** | [nist.gov/cyberframework](https://www.nist.gov/cyberframework) | Risk, identify/protect/detect/respond/recover |
| **NIST SP 800 series** | [csrc.nist.gov](https://csrc.nist.gov/publications/sp800) | Controls, IR, crypto, access control |
| **MITRE ATT&CK** | [attack.mitre.org](https://attack.mitre.org/) | Tactics, techniques, matrices |
| **OWASP Top 10** | [owasp.org/www-project-top-ten](https://owasp.org/www-project-top-ten/) | Web application risks |
| **OWASP Cheat Sheet Series** | [cheatsheetseries.owasp.org](https://cheatsheetseries.owasp.org/) | Secure coding / testing notes |
| **CISA** | [cisa.gov](https://www.cisa.gov/) | Advisories, best practices, free resources |

### Networking & protocols

| Resource | Link |
|----------|------|
| IETF RFCs | [rfc-editor.org](https://www.rfc-editor.org/) |
| Wireshark docs | [wireshark.org/docs](https://www.wireshark.org/docs/) |
| Nmap reference | [nmap.org/book/man.html](https://nmap.org/book/man.html) |

### Safe practice platforms (authorized / intentional)

| Platform | Notes |
|----------|--------|
| [OWASP Juice Shop](https://owasp.org/www-project-juice-shop/) | Intentionally vulnerable web app |
| [DVWA](https://github.com/digininja/DVWA) | Classic web vulns in a lab VM |
| [Hack The Box](https://www.hackthebox.com/) / [TryHackMe](https://tryhackme.com/) | Guided labs (follow their ToS) |
| Local VMs (VirtualBox / VMware / KVM) | Your own isolated network — preferred default for this course |

### Learning communities (read-only / ethical)

- Official docs and mailing lists of tools you use in the lab  
- Local DEF CON groups, OWASP chapters, university security clubs — where rules of engagement are clear  

Always verify license and terms before using any external lab or dataset.

---

## License

MIT License — see [`LICENSE`](LICENSE).

**Educational-use notice:** Lesson text, diagrams, and example scripts are intended for authorized laboratory learning only. The license does **not** grant permission to attack, scan, or access systems without authorization. Users are solely responsible for complying with applicable laws and institutional rules.

---

## Contributing / feedback

Issues and improvements that keep content accurate, safe, and progressive are welcome. Do not submit material that provides real-world attack recipes against third-party systems.

---

**Last updated:** 2026-10-25

# CreateBy: `CHESyrian` With Help `Grok`
