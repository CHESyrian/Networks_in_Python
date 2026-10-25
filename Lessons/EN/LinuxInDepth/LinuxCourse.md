# LinuxCourse

A practical Linux command-line course organized into three levels:

1. **Beginner** — navigation, files, permissions, help, and simple text work.
2. **Intermediate** — processes, packages, networking, storage, archives, and shell scripting.
3. **Expert** — troubleshooting, performance, security, services, advanced permissions, and automation.

## How to use this course

- Run commands in a disposable virtual machine or a test directory.
- Read the **syntax**, **arguments**, **options**, and **attributes** sections before executing a command.
- Prefer `man command`, `command --help`, and local documentation when a command differs between distributions.
- Never test destructive commands on important data. Options such as `rm -rf`, `dd`, `mkfs`, `chmod -R`, `chown -R`, and `kill -9` require special care.

## Terminology

- **Command**: the executable, such as `ls` or `grep`.
- **Argument**: a value supplied to a command, usually a path, pattern, name, or number.
- **Option / flag**: a switch that changes behavior, such as `-l` or `--all`.
- **Attribute**: metadata or a property associated with a file, process, filesystem, or command. For example, file permissions are attributes, while `ls -l` displays them.
- **Pipeline**: sends one command's output to another command with `|`.
- **Redirection**: sends output to or reads input from a file using `>`, `>>`, `<`, or `2>`.

## Suggested progression

| Level | Main outcome | Practice target |
|---|---|---|
| Beginner | Work safely with files and directories | Create a project tree and inspect it |
| Intermediate | Operate and troubleshoot a Linux system | Monitor a process and diagnose a listening port |
| Expert | Automate and harden systems | Write a safe backup or health-check script |

## Files

- [`01-beginner.md`](01-beginner.md)
- [`02-intermediate.md`](02-intermediate.md)
- [`03-expert.md`](03-expert.md)
- [`cybsec-commands.md`](cybsec-commands.md) — defensive cybersecurity command reference
- [`04-command-line-labs.md`](04-command-line-labs.md) — practical command-line workflows and labs
