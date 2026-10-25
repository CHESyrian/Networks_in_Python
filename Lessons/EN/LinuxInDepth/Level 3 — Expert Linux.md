# Level 3 — Expert Linux

> Expert work combines commands with system models: processes, filesystems, permissions, networking, kernel interfaces, and failure modes.

## 1. `strace` — trace system calls

```bash
strace [OPTION]... COMMAND [ARG]...
strace -p PID
```

**Useful options:**

- `-f` — follow child processes.
- `-e trace=FILE,NETWORK,PROCESS` — limit syscall classes.
- `-e trace=%file` — file-related calls.
- `-p PID` — attach to an existing process.
- `-o FILE` — write trace output to a file.
- `-tt` — include timestamps with microseconds.

**Examples:**

```bash
strace -f -e trace=file -o trace.log ./app
strace -p 1234 -e trace=network
```

**Attributes:** System call name, arguments, return value, `errno`, process ID, and timing. Trace only with authorization; tracing can expose sensitive data and add overhead.

---

## 2. `lsof` and `/proc` — map processes to resources

```bash
lsof [OPTION] [NAME]
cat /proc/PID/status
cat /proc/PID/fd/FD
```

**Examples:**

```bash
sudo lsof -iTCP:443 -sTCP:LISTEN
sudo lsof +L1
tr '\0' ' ' < /proc/1234/cmdline; echo
cat /proc/meminfo
```

**Attributes:** Open file descriptor, access mode, inode, device, socket endpoint, process, user, and namespace context. `/proc` is a virtual kernel interface, so many values are live rather than ordinary disk files.

---

## 3. `perf` — profile CPU and system behavior

```bash
perf stat [OPTION] COMMAND
perf record [OPTION] COMMAND
perf report [OPTION]
```

**Examples:**

```bash
perf stat -d ./benchmark
perf record -g -- ./application
perf report
```

**Important options:** `-e EVENT` choose events, `-a` all CPUs, `-p PID` attach to a process, `-g` call graphs, `-F FREQUENCY` sampling frequency.

**Attributes:** Cycles, instructions, cache misses, branch misses, context switches, samples, and call stacks. Kernel permissions may restrict profiling.

---

## 4. `nice`, `renice`, `ionice`, and `taskset` — influence scheduling

```bash
nice -n ADJUSTMENT COMMAND
renice -n VALUE -p PID
ionice -c CLASS -n LEVEL -p PID
taskset -c CPU_LIST COMMAND
```

**Examples:**

```bash
nice -n 10 long-job
sudo renice -n 5 -p 1234
ionice -c 3 -p 1234
taskset -c 2,3 ./worker
```

**Attributes:** CPU niceness, I/O scheduling class/priority, CPU affinity, effective user, and cgroup constraints. A higher nice value generally means less CPU priority; permissions and scheduler policy still matter.

---

## 5. `mount`, `findmnt`, and `mountpoint` — understand filesystems

```bash
findmnt [OPTION] [TARGET|SOURCE]
sudo mount [OPTION] DEVICE DIRECTORY
mountpoint [OPTION] DIRECTORY
```

**Examples:**

```bash
findmnt -t ext4,xfs
findmnt -no SOURCE,FSTYPE,OPTIONS /
mountpoint -q /mnt/data && echo mounted
sudo mount -o ro /dev/sdb1 /mnt/recovery
```

**Attributes:** Source device, target, filesystem type, mount options, propagation mode, and read-only/read-write state. Inspect before modifying `/etc/fstab` or mounting unknown devices.

---

## 6. `getfacl` and `setfacl` — use POSIX ACLs

```bash
getfacl [OPTION] FILE...
setfacl [OPTION] ACL_SPEC FILE...
```

**Examples:**

```bash
getfacl shared/
setfacl -m u:alice:rwx shared/
setfacl -m g:qa:r-x shared/
setfacl -m d:g:qa:r-x shared/
setfacl -x u:alice shared/
```

**Options:** `-m` modify, `-x` remove, `-d` default ACL for new children, `-R` recursive, `-b` remove all extended ACL entries.

**Attributes:** Access ACL controls current objects; default ACL controls inherited entries in directories. The ACL mask limits effective permissions for named users, named groups, and the owning group.

---

## 7. `setcap` and `getcap` — manage file capabilities

```bash
getcap FILE...
sudo setcap CAPABILITY+ep FILE
sudo setcap -r FILE
```

**Example:**

```bash
sudo setcap 'cap_net_bind_service=+ep' ./server
getcap ./server
```

**Attributes:** Linux capabilities split parts of root privilege into units such as `cap_net_bind_service`. `e` is effective, `p` permitted, and `i` inheritable. Grant the smallest capability needed and audit binaries afterward.

---

## 8. `openssl s_client` and `openssl x509` — inspect TLS

```bash
openssl s_client -connect HOST:PORT -servername HOST
openssl x509 -in CERTIFICATE -text -noout
```

**Examples:**

```bash
printf '' | openssl s_client -connect example.com:443 -servername example.com 2>/dev/null
openssl x509 -in server.crt -noout -subject -issuer -dates -fingerprint
```

**Attributes:** Subject, issuer, SANs, validity window, key type/size, signature algorithm, protocol, cipher, and certificate chain. Inspection is not the same as verification; use `-verify_return_error` and trusted CA settings when testing validation.

---

## 9. `nft` — inspect and manage firewall rules

```bash
sudo nft list ruleset
sudo nft list table inet FILTER_TABLE
sudo nft -a list ruleset
```

**Attributes:** Family, table, chain, hook, priority, policy, rule handle, match expression, counter, and verdict (`accept`, `drop`, `reject`).

**Safety:** Export or record the current ruleset before changes. A bad remote firewall rule can lock you out. Prefer the distribution's persistent firewall management workflow rather than relying on an ephemeral command.

---

## 10. `rsync` — efficient and attribute-aware synchronization

```bash
rsync [OPTION]... SOURCE... DESTINATION
```

**Important options:**

- `-a` — archive mode (`-rlptgoD`); preserve common attributes.
- `-A` — preserve ACLs; `-X` — preserve extended attributes.
- `-H` — preserve hard links; `-S` — handle sparse files.
- `-n` or `--dry-run` — preview changes.
- `--delete` — remove destination files absent from source; dangerous.
- `-e 'ssh -p PORT'` — choose the remote shell.

**Examples:**

```bash
rsync -aHAXn --delete source/ destination/
rsync -a --info=progress2 ./project/ user@host:/srv/project/
```

**Safety:** Always run a dry run before using `--delete`; note that source paths ending in `/` copy contents, while paths without the trailing slash copy the directory itself.

---

## 11. `bash` strict mode and safe scripting

```bash
#!/usr/bin/env bash
set -Eeuo pipefail
trap 'printf "error at %s\n" "$LINENO" >&2' ERR
```

**Attributes:**

- `-e` — exit on unhandled command failure (under Bash's documented exceptions).
- `-u` — error on unset variables.
- `-o pipefail` — pipeline fails if any component fails.
- `-E` — inherit `ERR` traps in functions/subshells.

**Safe patterns:**

```bash
backup_dir="${1:?usage: $0 DIRECTORY}"
find "$backup_dir" -type f -print0 | while IFS= read -r -d '' file; do
  printf '%s\n' "$file"
done
```

Quote variables, use arrays for argument lists, avoid `eval`, validate paths, and make destructive operations opt-in.

---

## 12. `cron`, `systemd-run`, and timers — automate with visibility

**Crontab format:**

```text
MINUTE HOUR DAY_OF_MONTH MONTH DAY_OF_WEEK COMMAND
```

**Example:**

```text
15 2 * * * /usr/local/sbin/backup.sh >>/var/log/backup.log 2>&1
```

For transient work, inspect `systemd-run --on-calendar='daily' ...` and systemd timers. Capture logs, define timeouts, use absolute paths, and make scripts idempotent.

---

## Expert practice

1. Use `strace` to determine which files a test program opens.
2. Find a process holding a deleted file and explain its disk-space impact.
3. Profile a CPU-bound program with `perf stat` and `perf record`.
4. Create a shared directory with an ACL and a default ACL, then verify inheritance.
5. Build a dry-run `rsync` backup preserving ACLs and extended attributes.
6. Write a Bash health-check script with strict mode, logging, exit codes, and a timeout.
7. Document a firewall change with its exact rule handles and rollback procedure.
