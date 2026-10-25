# Lesson 9: File Handling and Final Project

## Learning objectives

- Open, read, write, and close text files safely
- Check every file operation for failure
- Choose appropriate file modes (`"r"`, `"w"`, `"a"`)
- Design a small multi-function program with clear ownership of data
- Complete the contact-book project end-to-end

## Prerequisites

Lessons 1–8. You can use structures, arrays, pointers, and functions.

## Opening and closing a file

```c
#include <stdio.h>

int main(void)
{
    FILE *file = fopen("notes.txt", "w");
    if (file == NULL) {
        perror("notes.txt");
        return 1;
    }

    fprintf(file, "First note\n");
    fprintf(file, "Second note\n");

    if (fclose(file) != 0) {
        perror("fclose");
        return 1;
    }
    return 0;
}
```

Always test the pointer returned by `fopen`. `NULL` means the open failed (missing file, permissions, etc.). `perror` prints a readable system message.

### Common modes

| Mode | Meaning |
|------|---------|
| `"r"` | Read an existing text file |
| `"w"` | Write; create new or truncate existing |
| `"a"` | Append; create if needed |
| `"r+"` | Read and write an existing file |
| `"rb"` / `"wb"` | Binary modes (later) |

### Reading lines

```c
char line[256];
FILE *file = fopen("notes.txt", "r");
if (file == NULL) {
    perror("notes.txt");
    return 1;
}

while (fgets(line, sizeof line, file) != NULL) {
    fputs(line, stdout);   // already contains newline if present
}
fclose(file);
```

For writing structured records, pick a simple text format (one record per line, fields separated by `|` or `,`) and document it.

### Writing and reading numbers

```c
fprintf(file, "%s|%s|%s\n", name, phone, email);

/* reading back — simple version */
if (fscanf(file, "%49[^|]|%24[^|]|%79[^\n]\n",
           name, phone, email) == 3) {
    /* success */
}
```

Field widths in the scan set help prevent overflows. For production code, prefer `fgets` + parsing.

## Final project: command-line contact book

Build a program that stores up to 100 contacts in memory and on disk.

### Data model

```c
typedef struct {
    char name[50];
    char phone[25];
    char email[80];
} Contact;
```

### Required features

1. **Add** a contact (reject when full)
2. **List** all contacts
3. **Search** by name (substring or exact — your choice, document it)
4. **Save** to `contacts.txt`
5. **Load** automatically at startup
6. **Quit** cleanly (offer to save if dirty, or always save)

### Suggested API

```c
void print_menu(void);
int  add_contact(Contact contacts[], size_t *count, size_t capacity);
void list_contacts(const Contact contacts[], size_t count);
void search_contacts(const Contact contacts[], size_t count);
int  save_contacts(const char *filename, const Contact contacts[], size_t count);
int  load_contacts(const char *filename, Contact contacts[], size_t *count, size_t capacity);
```

### Design advice

- Keep input, data management, and file I/O in separate functions
- Use `fgets` for all text input; strip the trailing newline with `strcspn`
- Validate that `*count < capacity` before adding
- Check every `fopen`, `fprintf`, `fclose`
- Compile with:

  ```bash
  gcc -std=c17 -Wall -Wextra -pedantic -g contacts.c -o contacts
  ```

- Test: empty file, missing file, full capacity, very long input, duplicate names, special characters

### Suggested file format

One contact per line:

```text
Ada Lovelace|555-0100|ada@example.com
Alan Turing|555-0101|alan@example.com
```

### Extension challenges

- Delete a contact by index or name
- Sort contacts alphabetically by name
- Replace the fixed array with a dynamically resized array
- Use CSV and decide how to handle commas inside fields
- Add a “dirty” flag and ask before quitting with unsaved changes
- Add basic email / phone format checks

## Course completion checklist

- [ ] I can compile a C program with warnings enabled
- [ ] I can choose basic data types and validate input
- [ ] I can write conditions and loops
- [ ] I can split a program into functions
- [ ] I understand array bounds and null-terminated strings
- [ ] I can explain what a pointer stores and free what I allocate
- [ ] I can define and use a structure
- [ ] I can open, read, write, and close a text file
- [ ] I completed the contact-book project

## Key ideas

File I/O can fail — always check. Separate concerns (UI, data, persistence). A small, well-tested project that uses every major idea from the beginner course is worth more than many disconnected exercises.
