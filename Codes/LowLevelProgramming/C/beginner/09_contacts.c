/* Lesson 9 — Minimal contact book (fixed capacity, text file)
 * gcc -std=c17 -Wall -Wextra -pedantic 09_contacts.c -o 09_contacts
 *
 * Commands: add | list | save | load | quit
 * File format: name|phone|email per line
 */
#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LEN 50
#define PHONE_LEN 25
#define EMAIL_LEN 80
#define LINE_LEN 160

typedef struct {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
} Contact;

static void strip_newline(char *s)
{
    s[strcspn(s, "\n")] = '\0';
}

static void print_menu(void)
{
    printf("\n1 add  2 list  3 save  4 load  5 quit\n> ");
}

static int add_contact(Contact *c, size_t *count, size_t capacity)
{
    if (*count >= capacity) {
        printf("Full.\n");
        return 0;
    }
    Contact *dst = &c[*count];
    printf("Name: ");
    if (!fgets(dst->name, NAME_LEN, stdin)) return 0;
    strip_newline(dst->name);
    printf("Phone: ");
    if (!fgets(dst->phone, PHONE_LEN, stdin)) return 0;
    strip_newline(dst->phone);
    printf("Email: ");
    if (!fgets(dst->email, EMAIL_LEN, stdin)) return 0;
    strip_newline(dst->email);
    (*count)++;
    return 1;
}

static void list_contacts(const Contact *c, size_t count)
{
    if (count == 0) {
        printf("(empty)\n");
        return;
    }
    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s | %s | %s\n", i + 1, c[i].name, c[i].phone, c[i].email);
    }
}

static int save_contacts(const char *path, const Contact *c, size_t count)
{
    FILE *f = fopen(path, "w");
    if (!f) {
        perror(path);
        return 0;
    }
    for (size_t i = 0; i < count; i++) {
        fprintf(f, "%s|%s|%s\n", c[i].name, c[i].phone, c[i].email);
    }
    fclose(f);
    printf("Saved %zu contact(s).\n", count);
    return 1;
}

static int load_contacts(const char *path, Contact *c, size_t *count, size_t capacity)
{
    FILE *f = fopen(path, "r");
    if (!f) {
        perror(path);
        return 0;
    }
    char line[LINE_LEN];
    size_t n = 0;
    while (n < capacity && fgets(line, sizeof line, f)) {
        strip_newline(line);
        if (line[0] == '\0') continue;
        char *name = strtok(line, "|");
        char *phone = strtok(NULL, "|");
        char *email = strtok(NULL, "|");
        if (!name || !phone || !email) continue;
        snprintf(c[n].name, NAME_LEN, "%s", name);
        snprintf(c[n].phone, PHONE_LEN, "%s", phone);
        snprintf(c[n].email, EMAIL_LEN, "%s", email);
        n++;
    }
    fclose(f);
    *count = n;
    printf("Loaded %zu contact(s).\n", n);
    return 1;
}

int main(void)
{
    Contact contacts[MAX_CONTACTS];
    size_t count = 0;
    char choice[16];
    const char *path = "contacts.txt";

    load_contacts(path, contacts, &count, MAX_CONTACTS);

    for (;;) {
        print_menu();
        if (!fgets(choice, sizeof choice, stdin)) break;
        strip_newline(choice);
        if (strcmp(choice, "1") == 0 || strcmp(choice, "add") == 0) {
            add_contact(contacts, &count, MAX_CONTACTS);
        } else if (strcmp(choice, "2") == 0 || strcmp(choice, "list") == 0) {
            list_contacts(contacts, count);
        } else if (strcmp(choice, "3") == 0 || strcmp(choice, "save") == 0) {
            save_contacts(path, contacts, count);
        } else if (strcmp(choice, "4") == 0 || strcmp(choice, "load") == 0) {
            load_contacts(path, contacts, &count, MAX_CONTACTS);
        } else if (strcmp(choice, "5") == 0 || strcmp(choice, "quit") == 0) {
            save_contacts(path, contacts, count);
            break;
        } else {
            printf("Unknown command.\n");
        }
    }
    return 0;
}
