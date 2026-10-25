# Linux Command-Line Labs

This file turns Linux commands into practical workflows. Complete the labs in a disposable directory or virtual machine.

## Lab safety setup

```bash
mkdir -p ~/linux-lab/{data,output,backup,logs}
cd ~/linux-lab
printf 'alice,engineering,82\nbob,sales,91\ncarol,engineering,76\n' > data/scores.csv
printf 'INFO login success user=alice\nWARN disk usage high\nERROR connection timeout\nINFO backup complete\n' > logs/app.log
```

Useful shell attributes:

- `~` — current user's home directory.
- `$HOME` — home-directory environment variable.
- `$(command)` — command substitution.
- `>` — overwrite output; `>>` — append output.
- `2>` — redirect standard error.
- `&&` — run the next command only after success.
- `\` — continue a command on the next line.

---

## Lab 1 — Navigate and inspect safely

**Goal:** Verify location, list files, and inspect metadata without changing data.

```bash
pwd
find . -maxdepth 2 -print
ls -lah data logs
stat data/scores.csv
file data/scores.csv
```

**What to observe:**

- `pwd` confirms the working directory.
- `find -maxdepth 2` limits recursion.
- `ls -lah` shows hidden files and human-readable sizes.
- `stat` displays permissions, ownership, timestamps, inode, and size.
- `file` identifies content type.

**Challenge:** Display only regular files under `data/` with their permissions and sizes.

---

## Lab 2 — Search and filter text

**Goal:** Extract useful information from a log.

```bash
grep -n 'ERROR' logs/app.log
grep -nEi 'warn|error' logs/app.log
grep -v '^INFO' logs/app.log
awk '{print $1, $2, $3}' logs/app.log
```

**Command attributes:**

- `grep -n` includes line numbers.
- `grep -E` enables extended patterns.
- `grep -i` ignores case.
- `grep -v` excludes matching lines.
- `awk` processes fields; `$1`, `$2`, and `$3` represent fields.

**Challenge:** Count each log level.

```bash
awk '{count[$1]++} END {for (level in count) print level, count[level]}' logs/app.log
```

---

## Lab 3 — Pipelines and CSV analysis

**Goal:** Find the highest score and filter a field.

```bash
cat data/scores.csv
cut -d, -f1 data/scores.csv
sort -t, -k3,3nr data/scores.csv
awk -F, '$2 == "engineering" {print $1, $3}' data/scores.csv
```

**Options and attributes:**

- `cut -d,` uses comma as the delimiter.
- `-f1` selects the first field.
- `sort -t,` sets the delimiter.
- `-k3,3nr` sorts field 3 numerically and in reverse order.
- `awk -F,` sets the input field separator.

**Challenge:** Calculate the average score for engineering.

```bash
awk -F, '$2 == "engineering" {sum += $3; count++} END {print sum / count}' data/scores.csv
```

---

## Lab 4 — Redirection and evidence reports

**Goal:** Create a repeatable report while separating normal output and errors.

```bash
{
  printf 'Report time: '; date -Is
  printf 'Host: '; hostname
  printf 'User: '; whoami
  printf '\nFiles:\n'
  find . -maxdepth 2 -type f -printf '%M %u %g %s %p\n'
} > output/report.txt 2> output/report-errors.txt

cat output/report.txt
cat output/report-errors.txt
```

**Why it matters:** A report is easier to review and share than a terminal scrollback buffer. Keeping `stderr` separate shows whether collection completed cleanly.

**Challenge:** Add a SHA-256 checksum file.

```bash
sha256sum output/report.txt > output/report.sha256
sha256sum --check output/report.sha256
```

---

## Lab 5 — Find files by attributes

**Goal:** Search by type, name, size, time, and permissions.

```bash
find . -type f -name '*.log' -print
find . -type f -size +1k -ls
find . -type f -mmin -60 -print
find . -type f -perm -o+r -print
```

**Attributes:**

- `-type f` — regular files.
- `-name` — filename pattern.
- `-size +1k` — greater than one 1024-byte block.
- `-mmin -60` — modified within the last 60 minutes.
- `-perm -o+r` — readable by others.
- `-ls` — detailed output similar to `ls -l`.

**Safety pattern:** Preview matches with `-print` before using `-delete` or `-exec`.

---

## Lab 6 — Permissions and access troubleshooting

**Goal:** Understand why a user can or cannot access a path.

```bash
mkdir -p private/nested
printf 'confidential\n' > private/nested/secret.txt
chmod 700 private
chmod 600 private/nested/secret.txt
ls -ld private private/nested
namei -l private/nested/secret.txt
```

**Change and verify permissions:**

```bash
chmod u+x private
chmod u+rw,go-rwx private/nested/secret.txt
stat -c '%A %a %U %G %n' private/nested/secret.txt
```

**Key rule:** Directory `x` means traversal/search. A user needs execute permission on every parent directory in the path, not just on the file.

**Challenge:** Create a group-readable file with mode `640` and verify its numeric and symbolic permissions.

---

## Lab 7 — Processes and resource usage

**Goal:** Find and interpret running processes.

```bash
ps -eo pid,ppid,user,stat,%cpu,%mem,etime,cmd --sort=-%mem | head
pgrep -a -f bash
uptime
free -h
```

**Attributes:**

- PID and PPID identify the process and its parent.
- `STAT` shows process state and flags.
- `%CPU` and `%MEM` show recent resource use.
- `ETIME` shows elapsed runtime.
- `free -h` reports total, used, available, and swap memory.

**Safe process exercise:**

```bash
sleep 300 &
pid=$!
printf 'Started PID=%s\n' "$pid"
ps -p "$pid" -o pid,ppid,stat,cmd
kill -TERM "$pid"
wait "$pid" 2>/dev/null || true
```

Use `TERM` before `KILL`; give a process an opportunity to clean up.

---

## Lab 8 — Network inspection

**Goal:** Identify interfaces, routes, DNS, and listening sockets.

```bash
ip -br address
ip route
ss -tulpen
getent hosts example.org
curl --fail --silent --show-error --head https://example.org
```

**Options:**

- `ip -br` — brief output.
- `ss -tulpen` — TCP/UDP listening sockets with numeric endpoints and process details.
- `getent hosts` — resolve through the system's configured name-service path.
- `curl --head` — request headers only; `--fail` returns failure for HTTP errors.

**Challenge:** Record the default route, DNS result, and HTTP status headers in a report.

---

## Lab 9 — Archive and verify a backup

**Goal:** Create a compressed archive, inspect it, extract it, and compare files.

```bash
tar -czf backup/linux-lab.tar.gz data logs output

tar -tzf backup/linux-lab.tar.gz
mkdir -p restore
tar -xzf backup/linux-lab.tar.gz -C restore

diff -ru data restore/data
sha256sum backup/linux-lab.tar.gz
```

**Options:**

- `-c` create; `-t` list; `-x` extract.
- `-z` gzip compression.
- `-f` specify archive filename.
- `-C` change extraction directory.

**Safety:** List an archive before extracting it, and extract untrusted archives into a dedicated directory.

---

## Lab 10 — Write a robust command-line script

**Goal:** Create a script with arguments, validation, logging, and exit status.

Create `scripts/check-lab.sh`:

```bash
#!/usr/bin/env bash
set -Eeuo pipefail

usage() {
  printf 'Usage: %s DIRECTORY\n' "$0" >&2
}

if [[ $# -ne 1 ]]; then
  usage
  exit 64
fi

dir=$1
if [[ ! -d "$dir" ]]; then
  printf 'Not a directory: %s\n' "$dir" >&2
  exit 66
fi

printf 'Checked: %s\n' "$dir"
printf 'Files: %s\n' "$(find -- "$dir" -type f | wc -l)"
printf 'Bytes: %s\n' "$(du -sb -- "$dir" | awk '{print $1}')"
```

Run it:

```bash
chmod u+x scripts/check-lab.sh
scripts/check-lab.sh .
scripts/check-lab.sh missing-directory || printf 'Expected failure: exit=%s\n' "$?"
```

**Script attributes:**

- `$#` — number of arguments.
- `$0` — script name.
- `$1` — first argument.
- `[[ ... ]]` — Bash conditional expression.
- Exit `64` indicates command-line usage error; exit `66` indicates an input/open problem.
- Quoting `"$dir"` protects spaces and wildcard characters.

---

## Final project — Linux host report

Create `scripts/host-report.sh` that writes a timestamped report containing:

1. Hostname, user, kernel, and uptime.
2. Current logins.
3. Top processes by CPU and memory.
4. Listening sockets.
5. Filesystem usage and mounts.
6. Recent high-priority journal entries, if available.
7. A SHA-256 manifest for the report.

Recommended structure:

```bash
#!/usr/bin/env bash
set -Eeuo pipefail
umask 077

out="${1:-./output/host-report-$(date +%Y%m%dT%H%M%S)}"
mkdir -p -- "$out"

{
  date -Is
  hostnamectl 2>/dev/null || hostname
  id
  uname -a
  uptime
  printf '\n== logins ==\n'; who -a || true
  printf '\n== processes ==\n'; ps -eo pid,ppid,user,%cpu,%mem,stat,cmd --sort=-%cpu | head -21
  printf '\n== sockets ==\n'; ss -tulpen || true
  printf '\n== storage ==\n'; df -hT
  printf '\n== mounts ==\n'; findmnt
} >"$out/report.txt"

sha256sum "$out/report.txt" >"$out/SHA256SUMS"
printf 'Report: %s\n' "$out"
```

## Completion checklist

- [ ] I can explain arguments versus options.
- [ ] I can use a pipeline and redirect output safely.
- [ ] I can inspect permissions, processes, sockets, and filesystems.
- [ ] I preview destructive `find`, `rm`, `rsync`, and firewall operations.
- [ ] I can write a script that validates input and returns meaningful exit codes.
- [ ] I can produce a reproducible report with timestamps and hashes.
