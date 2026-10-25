# Level 2 — Intermediate Linux

## 1. `find` — search by filesystem attributes

**Syntax:**

```bash
find PATH... [EXPRESSION]
```

**Tests and actions:**

- `-name 'PATTERN'` — match the basename; quote shell globs.
- `-type f` / `-type d` / `-type l` — regular file, directory, or symbolic link.
- `-size +100M` — larger than 100 MiB; `-mtime -7` — modified within 7 days.
- `-user NAME` / `-perm MODE` — match owner or permissions.
- `-maxdepth N` — limit traversal depth.
- `-print0` — NUL-delimit output for safe filenames.
- `-exec COMMAND {} +` — run a command on batches of matches.

**Examples:**

```bash
find ~/project -type f -name '*.log'
find /var/tmp -type f -mtime +7 -print
find . -type f -print0 | xargs -0 file
find . -type f -name '*.sh' -exec chmod u+x {} +
```

**Safety:** Test a `find` expression with `-print` before replacing it with a destructive action.

---

## 2. `grep` — search text

```bash
grep [OPTION]... PATTERN [FILE...]
```

**Options:**

- `-i` — case-insensitive.
- `-n` — show line numbers.
- `-r` or `-R` — recurse through directories.
- `-E` — extended regular expressions.
- `-v` — invert the match.
- `-w` — match whole words.
- `-C N` — show N context lines.

**Examples:**

```bash
grep -n 'ERROR' application.log
grep -RIn --exclude-dir=.git 'TODO' .
grep -E '^(WARN|ERROR):' application.log
```

**Exit status attribute:** `0` means a match was found, `1` means no match, and `2` generally means an error.

---

## 3. `sort`, `uniq`, `cut`, `tr`, and `awk` — transform text

```bash
sort [OPTION] [FILE...]
uniq [OPTION] [FILE]
cut -d DELIMITER -f FIELD [FILE...]
tr SET1 SET2
awk 'PROGRAM' [FILE...]
```

**Examples:**

```bash
sort names.txt | uniq -c | sort -nr
cut -d: -f1 /etc/passwd
tr '[:lower:]' '[:upper:]' < input.txt
awk -F: '{ print $1, $3 }' /etc/passwd
```

**Important options:** `sort -n` numeric, `sort -h` human-readable numbers, `sort -k N` by key; `uniq` only detects adjacent duplicates, so sort first.

---

## 4. `ps`, `top`, and `kill` — inspect and control processes

```bash
ps [OPTION]
top [OPTION]
kill [OPTION] PID...
```

**Commands and options:**

- `ps aux` — all users, including processes without a terminal, in BSD format.
- `ps -ef` — full-format process listing.
- `top -b -n 1` — one non-interactive snapshot.
- `kill -TERM PID` — request graceful termination.
- `kill -HUP PID` — commonly ask a daemon to reload configuration.
- `kill -KILL PID` — force termination; use only when graceful termination fails.

**Attributes:** PID identifies a process; PPID identifies its parent; `%CPU`, `%MEM`, state, start time, and command help explain behavior.

**Examples:**

```bash
ps -eo pid,ppid,user,%cpu,%mem,stat,cmd --sort=-%cpu
pgrep -a ssh
kill -TERM 1234
```

---

## 5. `systemctl` and `journalctl` — manage services and logs

```bash
systemctl [COMMAND] [UNIT]
journalctl [OPTION]... [MATCHES]
```

**`systemctl` commands:**

- `status UNIT` — current state and recent log lines.
- `start UNIT`, `stop UNIT`, `restart UNIT` — control a running service.
- `enable UNIT` — start at boot; `disable UNIT` — do not start at boot.
- `is-active UNIT`, `is-enabled UNIT` — script-friendly checks.

**`journalctl` options:**

- `-u UNIT` — filter by service.
- `-b` — current boot; `-b -1` — previous boot.
- `-f` — follow new entries.
- `-p warning..alert` — priority range.
- `--since '1 hour ago'` — time filter.

**Examples:**

```bash
systemctl status ssh
journalctl -u ssh --since today
journalctl -p warning..alert -b
```

**Safety:** Changing service state may affect availability. Inspect status and logs before restarting production services.

---

## 6. `ip`, `ss`, and `curl` — inspect networking

```bash
ip [OBJECT] [COMMAND]
ss [OPTION]...
curl [OPTION]... URL
```

**Examples:**

```bash
ip address show
ip route show
ss -tulpn
curl -I https://example.com
curl --fail --silent --show-error https://example.com/health
```

**Options and attributes:**

- `ss -t` TCP, `-u` UDP, `-l` listening, `-p` process, `-n` numeric.
- `curl -I` headers only, `-L` follow redirects, `-o FILE` output file, `-sS` quiet but show errors, `-f` fail on HTTP errors.
- Interface state, IP address, prefix, default route, listening address, and port are key network attributes.

---

## 7. `df`, `du`, and `lsblk` — inspect storage

```bash
df [OPTION]... [FILE...]
du [OPTION]... [FILE...]
lsblk [OPTION]... [DEVICE...]
```

**Examples:**

```bash
df -hT
du -xhd1 /var | sort -h
lsblk -f
```

**Options:** `df -T` filesystem type, `du -x` stay on one filesystem, `du -d 1` depth, `lsblk -f` filesystems and UUIDs.

**Attributes:** Capacity, used space, available space, mount point, filesystem type, UUID, and block-device relationship.

---

## 8. `tar` and `gzip` — archive and compress

```bash
tar [OPTION]... [FILE]...
gzip [OPTION]... [FILE]...
```

**Examples:**

```bash
tar -czf project-2026-09-27.tar.gz project/
tar -xzf project-2026-09-27.tar.gz -C restore/
tar -tzf project-2026-09-27.tar.gz
```

**Option letters:** `c` create, `x` extract, `t` list, `z` gzip, `j` bzip2, `J` xz, `f` archive filename, `v` verbose.

**Safety:** List an archive with `-t` before extracting it; extract into a controlled directory when the archive is untrusted.

---

## 9. `apt` / `dnf` — manage packages

**Debian/Ubuntu:**

```bash
sudo apt update
apt search KEYWORD
apt show PACKAGE
sudo apt install PACKAGE
sudo apt remove PACKAGE
```

**Fedora/RHEL:**

```bash
sudo dnf search KEYWORD
sudo dnf info PACKAGE
sudo dnf install PACKAGE
sudo dnf remove PACKAGE
```

**Attributes:** Repository, package version, dependencies, installed state, configuration files, and package origin. `update` refreshes package metadata; it does not upgrade packages by itself.

---

## 10. Shell pipelines, redirection, and exit status

```bash
COMMAND1 | COMMAND2
COMMAND > file
COMMAND >> file
COMMAND 2> errors.log
COMMAND1 && COMMAND2
COMMAND1 || COMMAND2
```

**Examples:**

```bash
journalctl -u ssh | grep -i failed > failed-logins.txt
printf '%s\n' "$(date -Is)" >> activity.log
command --check && echo 'valid' || echo 'failed'
```

**Attributes:** Standard input is file descriptor 0, standard output is 1, and standard error is 2. `$?` contains the previous command's exit status.

---

## Intermediate practice

1. Find files larger than 50 MiB under `/var` without crossing filesystem boundaries.
2. Identify the top five processes by memory use.
3. Determine which process is listening on TCP port 22.
4. Find warnings from the current boot with `journalctl`.
5. Create, inspect, and safely extract a compressed archive.
6. Write a pipeline that counts the most frequent words in a text file.
