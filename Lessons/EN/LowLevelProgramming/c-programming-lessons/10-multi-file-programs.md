# Lesson 10: Multi-file Programs and Headers

## Learning objectives

- Split a program into headers (`.h`) and source files (`.c`)
- Write include guards and keep interfaces minimal
- Compile sources separately into object files and link them
- Use `static` for file-private functions and objects
- Diagnose common linker errors (undefined reference, multiple definition)

## Prerequisites

Beginner course completed. Comfortable with functions, structures, and pointers.

## Why multi-file programs?

As programs grow, a single file becomes hard to navigate and slow to rebuild. Modules let you:

- Separate **interface** (what callers may use) from **implementation** (how it works)
- Recompile only changed files
- Reuse the same module in several programs
- Hide private helpers

## A small module

**`math_utils.h`** — public interface:

```c
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

int clamp_int(int value, int minimum, int maximum);

#endif
```

**`math_utils.c`** — implementation:

```c
#include "math_utils.h"

int clamp_int(int value, int minimum, int maximum)
{
    if (value < minimum) {
        return minimum;
    }
    if (value > maximum) {
        return maximum;
    }
    return value;
}
```

**`main.c`** — client:

```c
#include <stdio.h>
#include "math_utils.h"

int main(void)
{
    printf("%d\n", clamp_int(120, 0, 100));  /* prints 100 */
    return 0;
}
```

Compile together:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c math_utils.c -o app
```

Or compile separately (useful for larger projects):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -c main.c
gcc -std=c17 -Wall -Wextra -Wpedantic -c math_utils.c
gcc main.o math_utils.o -o app
```

## Header rules

1. **Include guards** (or `#pragma once`) prevent double inclusion.
2. Include the header that *declares* a function in the `.c` file that *defines* it — this catches signature mismatches early.
3. Put only the public API in the header. Keep helper functions out.
4. Use `static` for functions or file-scope objects that should be private to one translation unit.
5. Do **not** put ordinary global variable *definitions* in headers (that causes multiple-definition errors). Declarations with `extern` are acceptable when needed.
6. Prefer forward declarations over including heavy headers when only a pointer type is needed.

### Opaque types (preview)

You can hide a structure’s layout by declaring it in the header without defining it:

```c
/* person.h */
#ifndef PERSON_H
#define PERSON_H

typedef struct Person Person;   /* incomplete type */

Person *person_create(const char *name, int age);
void    person_destroy(Person *p);
void    person_print(const Person *p);

#endif
```

The full `struct Person { ... };` lives only in `person.c`. Callers cannot access members directly — a powerful encapsulation technique.

## Separate compilation and the linker

Each `.c` file is a **translation unit**. The compiler produces an object file (`.o`). The **linker** combines object files and libraries into an executable.

| Symptom | Likely cause |
|---------|----------------|
| `undefined reference to foo` | Declaration exists, but no definition was linked (missing `.c` or wrong name) |
| `multiple definition of foo` | The same non-`static` / non-`inline` definition appears in more than one object file (often a definition in a header) |
| Wrong behavior, clean build | Signature mismatch that somehow still linked (rare with proper header inclusion) |

## Recommended project layout

```text
project/
  include/          optional public headers
  src/
    main.c
    math_utils.c
    math_utils.h    or in include/
  Makefile
```

For small courses, keeping headers next to sources is fine.

## Practice

1. Create a `string_utils` module with a bounded string-copy function (`str_copy_bounded(dst, dst_size, src)`).
2. Create a `person` module whose structure is private; expose only create / destroy / print / get_age.
3. Split an earlier exercise (e.g. contact book helpers) into `input.c`, `contacts.c`, and `main.c`.
4. Introduce a deliberate declaration/definition mismatch and interpret the diagnostic.
5. Add a `static` helper in a `.c` file and confirm it is not callable from another file.

## Review questions

1. What problem do include guards solve?
2. Why should the implementation file include its own header?
3. When should a function be `static`?
4. What does “undefined reference” usually mean?

## Key ideas

Headers describe the contract; source files implement it. Compile units separately, link them, and keep private details out of headers. Opaque types and `static` are the main tools for encapsulation in C.
