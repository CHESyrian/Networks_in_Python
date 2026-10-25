# Level 1 — Beginner Linux

## 1. `pwd` — print the current directory

**Purpose:** Shows the absolute path of your current working directory.

**Syntax:**

```bash
pwd [OPTION]
```

**Common options:**

- `-L` — show the logical path, preserving symbolic links when possible.
- `-P` — show the physical path, resolving symbolic links.

**Arguments:** Normally none.

**Examples:**

```bash
pwd
pwd -P
```

**Attributes to notice:** The output is an absolute path such as `/home/alex/projects`.

---

## 2. `ls` — list directory contents

**Purpose:** Displays files and directories.

**Syntax:**

```bash
ls [OPTION]... [FILE]...
```

**Important options:**

- `-l` — long format: permissions, links, owner, group, size, timestamp, and name.
- `-a` — include hidden names beginning with `.`.
- `-h` — human-readable sizes; usually combined with `-l`.
- `-R` — recursively list subdirectories.
- `-t` — sort by modification time.
- `-S` — sort by size.
- `-d` — list the directory entry itself instead of its contents.

**Arguments:** One or more files or directories to inspect.

**Examples:**

```bash
ls
ls -lah
ls -lt /var/log
ls -ld /tmp
```

**Attributes shown by `ls -l`:**

```text
-rwxr-xr-- 1 alice developers 1240 Sep 27 12:00 script.sh
```

- First character: file type (`-` regular file, `d` directory, `l` symbolic link).
- Next nine characters: user, group, and other permission bits.
- `1`: hard-link count.
- `alice`: owner.
- `developers`: group.
- `1240`: size in bytes.
- Date/time: last modification time.

---

## 3. `cd` — change directory

**Purpose:** Changes the shell's current directory.

**Syntax:**

```bash
cd [DIRECTORY]
```

**Special arguments:**

- `..` — parent directory.
- `.` — current directory.
- `~` — current user's home directory.
- `-` — previous directory.
- No argument — home directory.

**Examples:**

```bash
cd /var/log
cd ..
cd ~/Documents
cd -
```

**Important attribute:** `cd` is usually a shell builtin because it must change the current shell process.

---

## 4. `mkdir` — create directories

**Syntax:**

```bash
mkdir [OPTION]... DIRECTORY...
```

**Options:**

- `-p` — create missing parent directories and do not fail if they already exist.
- `-m MODE` — set permissions immediately, such as `755`.
- `-v` — print each directory created.

**Examples:**

```bash
mkdir notes
mkdir -p ~/linux-lab/{docs,src,backups}
mkdir -m 700 private
```

**Attributes:** A newly created directory's final permissions are affected by the shell's `umask` unless `-m` is used.

---

## 5. `touch` — create or update timestamps

**Syntax:**

```bash
touch [OPTION]... FILE...
```

**Options:**

- `-a` — change access time only.
- `-m` — change modification time only.
- `-c` — do not create missing files.
- `-t [[CC]YY]MMDDhhmm[.ss]` — set a timestamp.

**Examples:**

```bash
touch todo.txt
 touch -c existing.txt
```

**Attribute:** If the file exists, `touch` updates timestamps without changing its content.

---

## 6. `cp` and `mv` — copy and move

**Syntax:**

```bash
cp [OPTION]... SOURCE... DESTINATION
mv [OPTION]... SOURCE... DESTINATION
```

**Useful options:**

- `-i` — ask before overwriting.
- `-v` — explain what is being done.
- `-r` or `-R` with `cp` — copy directories recursively.
- `-a` with `cp` — archive mode; preserve permissions, ownership where possible, timestamps, and symbolic links.

**Examples:**

```bash
cp -i report.txt report.bak
cp -a project/ project-backup/
mv draft.txt archive/
mv old-name.txt new-name.txt
```

**Safety note:** `mv` can overwrite a destination. Use `mv -i` when preserving existing data matters.

---

## 7. `rm` — remove files

**Syntax:**

```bash
rm [OPTION]... FILE...
```

**Options:**

- `-i` — ask before every removal.
- `-I` — ask once when removing many files.
- `-r` or `-R` — remove directories and their contents recursively.
- `-f` — ignore nonexistent files and never ask.

**Examples:**

```bash
rm -i unwanted.txt
rm -r empty-test-directory
```

**Safety:** Avoid combining `-r` and `-f` until you fully understand the target path. Check with `pwd` and `ls` first.

---

## 8. `cat`, `less`, and `head`/`tail` — read text

```bash
cat [OPTION]... [FILE]...
less [OPTION] FILE
head [OPTION]... [FILE]...
tail [OPTION]... [FILE]...
```

**Useful options:**

- `cat -n` — number lines.
- `less -N` — display line numbers; press `q` to quit.
- `head -n 20` — first 20 lines.
- `tail -n 20` — last 20 lines.
- `tail -f` — follow a growing file, useful for logs.

**Examples:**

```bash
less /var/log/syslog
tail -n 50 application.log
tail -f application.log
```

---

## 9. `man` and `--help` — get documentation

```bash
man COMMAND
COMMAND --help
```

**Examples:**

```bash
man ls
ls --help
man 5 passwd
```

**Attributes:** Manual sections include commands (1), system calls (2), library functions (3), configuration files (5), and administration commands (8).

---

## 10. `chmod` — change permissions

**Syntax:**

```bash
chmod [OPTION]... MODE FILE...
```

**Symbolic mode:**

- `u` — user/owner; `g` — group; `o` — others; `a` — all.
- `r` — read; `w` — write; `x` — execute.
- `+` add, `-` remove, `=` set exactly.

**Numeric mode:** `r=4`, `w=2`, `x=1`; sum each class.

**Examples:**

```bash
chmod u+x script.sh
chmod 640 private.txt
chmod -R u+rwX project/
```

**Attributes:** For a regular file, read means view content, write means modify content, and execute means run it. For a directory, `x` means traverse/search it, while `r` lists names and `w` creates/deletes entries.

---

## Beginner practice

1. Create `~/linux-lab/{docs,scripts,backup}`.
2. Create three files and inspect them with `ls -lah`.
3. Copy one file to `backup/`, then rename it.
4. Create a script containing `#!/usr/bin/env bash` and make it executable.
5. Use `man chmod` to verify the difference between symbolic and numeric modes.
