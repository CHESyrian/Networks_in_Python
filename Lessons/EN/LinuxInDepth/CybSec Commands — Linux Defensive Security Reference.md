# CybSec Commands — Linux Defensive Security Reference

This reference collects Linux commands useful for **defensive cybersecurity**, system auditing, incident response, network inspection, log analysis, and file-integrity checks.

> Use these commands only on systems and networks you own or are explicitly authorized to administer. Prefer read-only inspection first. Some commands require `sudo`; elevated access should be limited and logged.

## Command safety principles

- Confirm the target with `hostname`, `whoami`, `pwd`, and the exact path before acting.
- Start with read-only commands and save evidence to a controlled location.
- Preserve timestamps and original files when collecting evidence.
- Avoid changing, deleting, killing, or isolating anything until the response plan authorizes it.
- Quote paths and use `--` before filenames that may begin with `-`.
- Record the command, time, operator, host, and output hash for important evidence.

---

## 1. System and identity triage

### `hostname`, `hostnamectl`, `whoami`, `id`, `uname`

**Purpose:** Establish the host, current identity, operating system, kernel, architecture, and group memberships.

```bash
hostname
hostnamectl
whoami
id
uname -a
```

**Useful options and attributes:**

- `hostnamectl status` — system hostname and OS/kernel information.
- `id -u` — numeric user ID; `id -g` — primary group ID; `id -nG` — group names.
- `uname -r` — kernel release; `uname -m` — machine architecture.
- Important attributes: hostname, FQDN, OS version, kernel version, active user, UID, GID, groups, and architecture.

---

## 2. Login and session investigation

### `w`, `who`, `last`, `lastlog`, `users`

**Purpose:** Identify current and recent logins.

```bash
w
who -a
last -Fai
lastlog
users
```

**Options:**

- `who -a` — all available login/session details.
- `last -F` — full login and logout times.
- `last -a` — place the hostname at the end of each record.
- `lastlog -u USER` — inspect one account.

**Attributes to review:** username, terminal/TTY, source IP or hostname, login time, logout time, idle time, and session process.

---

## 3. Process and persistence triage

### `ps`, `pgrep`, `pstree`, `systemctl`

```bash
ps auxww --sort=-%cpu
ps -ef --forest
pgrep -a -f 'pattern'
pstree -aps PID
systemctl list-units --type=service --state=running
systemctl list-unit-files --state=enabled
```

**Options and attributes:**

- `ps auxww` — all users, wide command lines, sorted by CPU.
- `ps -ef --forest` — parent/child process relationships.
- `pgrep -a` — show matching command lines; `-f` — match the full command line.
- `pstree -a` — show arguments; `-p` — show PIDs; `-s` — show ancestors.
- Important attributes: PID, PPID, UID, start time, CPU/memory use, executable path, command arguments, and process state.

**Persistence checks:**

```bash
systemctl list-timers --all
crontab -l
sudo crontab -l
find /etc/cron* -type f -maxdepth 2 -ls
```

> Review scheduled tasks carefully. Do not remove suspected persistence until evidence has been preserved and the response process authorizes it.

---

## 4. Network state and listening services

### `ss`, `ip`, `lsof`

```bash
ss -tulpen
ss -antp
ip address show
ip route show
sudo lsof -nP -i
sudo lsof -nP -iTCP -sTCP:LISTEN
```

**Options:**

- `ss -t` TCP; `-u` UDP; `-l` listening; `-e` extended details; `-n` numeric; `-p` process.
- `ss -a` all sockets; `-o` timer information.
- `lsof -nP` avoids DNS and service-name resolution for stable, fast output.
- `ip -br address` gives concise interface/address output.

**Attributes:** local address, local port, remote address, remote port, protocol, connection state, PID/program, UID, interface, and routing table.

**Useful filters:**

```bash
ss -Hnt state established
ss -Hnt sport = :22
ss -Hunt '( dport = :53 or sport = :53 )'
```

---

## 5. DNS and TLS inspection

### `dig`, `resolvectl`, `openssl s_client`

```bash
dig example.org A +short
dig example.org MX
dig @1.1.1.1 example.org TXT +noall +answer
resolvectl status
resolvectl query example.org
printf '' | openssl s_client -connect example.org:443 -servername example.org 2>/dev/null
```

**Options and attributes:**

- `dig +short` — concise answer; `+noall +answer` — only the answer section.
- `dig +trace` — follow delegation from the root; use carefully because it generates many queries.
- `openssl s_client -servername` — send SNI for virtual-hosted TLS services.
- Review DNS record type, TTL, resolver, certificate subject/SANs, issuer, dates, protocol, cipher, and verification errors.

---

## 6. Logs and journal analysis

### `journalctl`, `grep`, `awk`, `zgrep`

```bash
sudo journalctl --since '24 hours ago'
sudo journalctl -p warning..alert -b
sudo journalctl -u ssh --since today
sudo journalctl _COMM=sshd
sudo journalctl -f
```

**Options:**

- `-b` current boot; `-b -1` previous boot.
- `-u UNIT` service; `-k` kernel messages; `-p` priority range.
- `--since` and `--until` time boundaries.
- `-o short-iso` stable timestamp format; `-o json` structured output.
- `-f` follow new events.

**Examples:**

```bash
sudo journalctl -o short-iso --since '2026-09-27 00:00' \
  | grep -Ei 'failed|invalid|authentication|sudo|denied'

sudo zgrep -hEi 'failed password|invalid user' /var/log/auth.log* \
  | awk '{print $1,$2,$3,$0}'
```

**Attributes:** timestamp, host, process, PID, UID, unit, priority, message, source address, and authentication result. Preserve the original log source and timezone context.

---

## 7. File and directory permissions

### `stat`, `ls`, `namei`, `find`

```bash
stat /path/to/file
ls -la /path/to/directory
namei -l /path/to/file
find / -xdev -type f -perm /6000 -ls 2>/dev/null
find / -xdev -type f -perm -002 -ls 2>/dev/null
```

**Options and attributes:**

- `stat -c '%A %a %U %G %s %y %n' FILE` — formatted permissions, numeric mode, owner, group, size, time, and name.
- `namei -l` — show permissions for every directory component in a path.
- `find -perm /6000` — match files with set-user-ID or set-group-ID bits.
- `find -perm -002` — files writable by others.
- Important attributes: file type, inode, device, owner, group, mode, ACL, timestamps, link count, and extended attributes.

> A permission finding is context-dependent. Validate ownership, package origin, intended service behavior, and whether a file is a mount or symbolic link before changing it.

---

## 8. ACLs, capabilities, and extended attributes

### `getfacl`, `getcap`, `getfattr`, `lsattr`

```bash
getfacl -p /path/to/file
sudo getcap -r /usr/bin /usr/sbin 2>/dev/null
getfattr -d -m- /path/to/file
lsattr /path/to/file
```

**Attributes:**

- POSIX ACL entries for owner, named users, group, named groups, mask, and others.
- File capabilities such as `cap_net_bind_service`.
- Extended attributes such as security labels and user-defined metadata.
- Ext4 attributes such as immutable (`i`) and append-only (`a`).

**Investigation note:** Unexpected capabilities or immutable attributes may be legitimate, but they deserve validation against package metadata and system baselines.

---

## 9. File-integrity and evidence hashing

### `sha256sum`, `sha512sum`, `md5sum`, `file`, `xxd`

```bash
sha256sum suspicious.bin
sha512sum evidence.log
file suspicious.bin
xxd -l 64 suspicious.bin
find evidence/ -type f -print0 | sort -z | xargs -0 sha256sum > evidence.sha256
sha256sum --check evidence.sha256
```

**Options:**

- `sha256sum -c FILE` — verify recorded checksums.
- `file -k` — continue after first match where supported.
- `xxd -l N` — inspect only the first N bytes.
- Use SHA-256 or SHA-512 for integrity records; MD5 may be retained only for compatibility or correlation.

**Evidence attributes:** hash algorithm, digest, path, collection time, collector identity, source host, and storage location.

---

## 10. Package and binary provenance

### Debian/Ubuntu and Fedora/RHEL examples

```bash
dpkg -S /usr/bin/curl
dpkg -V PACKAGE
apt-cache policy PACKAGE
rpm -qf /usr/bin/curl
rpm -V PACKAGE
rpm -Va
```

**Purpose:** Determine which package owns a file, whether package-managed files changed, and which repository/version supplied it.

**Attributes:** package name, version, architecture, vendor, install time, checksums, file owner, and repository origin.

> Package verification reports can include expected configuration changes. Investigate deviations instead of assuming every difference is malicious.

---

## 11. Disk, mounts, and deleted files

### `df`, `du`, `findmnt`, `lsof`

```bash
df -hT
du -xhd1 /var | sort -h
findmnt -o TARGET,SOURCE,FSTYPE,OPTIONS
sudo lsof +L1
```

**Options and attributes:**

- `df -hT` — human-readable usage and filesystem type.
- `du -x` — remain on one filesystem; `-d 1` — limit depth.
- `findmnt -o` — select source, target, filesystem type, and options.
- `lsof +L1` — open files with link count below one, often deleted but still held open.

**Response consideration:** Do not delete or truncate files simply to reclaim space during an investigation; preserve evidence and coordinate service-safe remediation.

---

## 12. Host firewall and packet capture

### `nft`, `iptables`, `tcpdump`

```bash
sudo nft list ruleset
sudo iptables -L -n -v --line-numbers
sudo tcpdump -D
sudo tcpdump -ni any 'host 192.0.2.10 and port 443' -c 100
sudo tcpdump -ni eth0 -w capture.pcap 'tcp port 22'
```

**Options:**

- `nft -a` — include rule handles.
- `iptables -n` — numeric addresses/ports; `-v` counters; `--line-numbers` rule positions.
- `tcpdump -i` interface; `-n` no name resolution; `-c` packet count; `-w` write pcap.
- BPF filters select protocol, host, network, port, or direction.

**Safety:** Packet captures may contain credentials, personal data, or session contents. Minimize scope, protect files, and follow retention and authorization requirements.

---

## 13. Namespaces and container inspection

### `lsns`, `nsenter`, `docker`, `podman`

```bash
lsns -t net,pid,mnt,user
sudo nsenter -t PID -n ss -lntup
docker ps --no-trunc
podman ps --all
```

**Attributes:** namespace type, namespace ID, owning PID, container ID, image digest, exposed ports, mounts, users, and capabilities.

**Safety:** `nsenter` executes commands inside another process's namespaces. Use read-only inspection first and verify the target PID carefully.

---

## 14. Safe collection script pattern

```bash
#!/usr/bin/env bash
set -Eeuo pipefail

out="${1:?usage: $0 OUTPUT_DIRECTORY}"
umask 077
mkdir -p -- "$out"

{
  date -Is
  hostnamectl 2>/dev/null || hostname
  id
  uname -a
  printf '\n--- processes ---\n'
  ps auxww
  printf '\n--- sockets ---\n'
  ss -tulpen
  printf '\n--- mounts ---\n'
  findmnt
} >"$out/host-triage.txt"

sha256sum "$out/host-triage.txt" >"$out/SHA256SUMS"
printf 'Collected evidence in %s\n' "$out"
```

**Why these attributes matter:** `set -Eeuo pipefail` improves failure visibility; `umask 077` restricts new evidence files; quoted variables prevent word splitting; `--` protects path arguments; the checksum supports later integrity verification.

---

## CybSec practice checklist

1. Build a read-only host triage report containing identity, kernel, processes, sockets, mounts, and recent authentication events.
2. Identify all listening TCP services and map each one to a process, binary, package, and systemd unit.
3. Review login history and authentication logs for a defined time window; document source IPs and outcomes.
4. Find world-writable files and SUID/SGID files on one filesystem, then validate each result before changing anything.
5. Hash a controlled evidence directory and verify the hash manifest after copying it.
6. Inspect a TLS endpoint and record certificate identity, issuer, validity, protocol, and cipher.
7. Write a response note that separates **observed facts**, **inferences**, **actions taken**, and **recommended next steps**.
