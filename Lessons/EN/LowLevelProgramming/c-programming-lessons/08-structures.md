# Lesson 8: Structures and Enumerations

## Learning objectives

- Define structures that group related data of different types
- Create, initialize, and access structure members with `.` and `->`
- Pass structures to functions by value and by pointer
- Use `typedef` to create clearer type names
- Work with arrays of structures
- Define enumerations for named integer constants

## Prerequisites

Lessons 1–7. Comfortable with arrays, pointers, and functions.

## Structures

A **structure** (`struct`) groups related values, possibly of different types, into a single type.

```c
struct Student {
    char name[50];
    int age;
    double grade;
};
```

This does not create a variable; it defines a *type*. Create values like this:

```c
struct Student student = {"Mina", 19, 91.5};
printf("%s: %.1f\n", student.name, student.grade);
```

Member access uses the **dot** operator: `student.name`.

### Pointers to structures

When you have a pointer to a structure, use the **arrow** operator `->`:

```c
void birthday(struct Student *s)
{
    s->age++;                 // same as (*s).age++
}

int main(void)
{
    struct Student mina = {"Mina", 19, 91.5};
    birthday(&mina);
    printf("%d\n", mina.age); // 20
    return 0;
}
```

Passing a pointer avoids copying the whole structure and lets the function modify the original.

When the function must not modify the structure, mark the pointer `const`:

```c
void print_student(const struct Student *s)
{
    printf("%s (%d) — %.1f\n", s->name, s->age, s->grade);
}
```

## `typedef`

`typedef` gives an existing type a new name. A common pattern:

```c
typedef struct {
    char name[50];
    int age;
    double grade;
} Student;

Student student = {"Mina", 19, 91.5};
```

Now you write `Student` instead of `struct Student`. Prefer names that describe the data (`Student`, `Contact`, `Point`), not generic names like `Data` or `Info`.

Do not use `typedef` merely to hide pointer types; that often reduces clarity.

## Arrays of structures

```c
Student class_list[3] = {
    {"Mina", 19, 91.5},
    {"Jon", 20, 84.0},
    {"Priya", 18, 95.2}
};

for (int i = 0; i < 3; i++) {
    printf("%s (%d)\n", class_list[i].name, class_list[i].age);
}
```

You can also allocate an array of structures dynamically:

```c
Student *roster = malloc(n * sizeof *roster);
```

## Nested structures

Structures can contain other structures:

```c
typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char title[80];
    Date published;
} Book;

Book b = {"The C Programming Language", {22, 2, 1978}};
printf("%d-%02d-%02d\n", b.published.year, b.published.month, b.published.day);
```

## Enumerations

An **enumeration** gives meaningful names to integer constants:

```c
typedef enum {
    TODO,
    IN_PROGRESS,
    DONE
} Status;

Status task = IN_PROGRESS;

switch (task) {
    case TODO:         printf("Not started\n"); break;
    case IN_PROGRESS:  printf("Working\n");     break;
    case DONE:         printf("Finished\n");    break;
}
```

By default values start at 0 and increase by one. You can assign explicit values when needed. The underlying type is an integer, so enums are convenient but not a strong separate type in classic C.

## Design notes

- Keep related fields together in one structure
- Pass large structures by pointer (especially into functions that only read them — use `const`)
- Initialize all members; partial initialization zeroes the rest in modern C
- Prefer clear member names over cryptic abbreviations

## Practice

1. Define a `Book` structure with title, author, and page count.
2. Write `void print_book(const Book *b)`.
3. Store five books in an array; find and print the book with the most pages.
4. Add a `Status` enum to a `Task` structure and print a human-readable status.
5. Write a function that updates a student’s grade through a pointer.
6. Define a `Point` with `x` and `y` and a function that returns the Euclidean distance between two points.

## Review questions

1. When do you use `.` versus `->`?
2. Why pass a structure by pointer instead of by value?
3. What does `typedef` buy you when defining structures?
4. How does an enumeration improve readability over raw integers?

## Key ideas

Structures model real-world records. Pass them by pointer when size or mutability matters, mark read-only parameters `const`, and use enumerations for named choices instead of magic numbers.
