/* Lesson 8 — Structures
 * gcc -std=c17 -Wall -Wextra -pedantic 08_structs.c -o 08_structs
 */
#include <stdio.h>

typedef struct {
    char name[50];
    int age;
    double grade;
} Student;

void print_student(const Student *s)
{
    printf("%s (%d) — %.1f\n", s->name, s->age, s->grade);
}

int main(void)
{
    Student class_list[3] = {
        {"Mina", 19, 91.5},
        {"Jon", 20, 84.0},
        {"Priya", 18, 95.2}
    };
    for (int i = 0; i < 3; i++) {
        print_student(&class_list[i]);
    }
    return 0;
}
