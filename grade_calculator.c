/*
 * Grade Calculator — GPA calculator in C
 *
 * Calculates a semester GPA from courses (credit hours + grade points
 * on a 0.0-4.0 scale), and optionally combines it with a previous
 * cumulative GPA to show the new cumulative GPA.
 *
 * Build:  gcc -std=c11 -Wall -Wextra -o grade_calculator grade_calculator.c
 * Run:    ./grade_calculator
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COURSES 50
#define NAME_LEN 64

typedef struct {
    char name[NAME_LEN];
    double credits;
    double points; /* grade points, 0.0 to 4.0 */
} Course;

/* Read a whole line and parse a double from it. Returns 1 on success. */
static int read_double(const char *prompt, double min, double max, double *out)
{
    char buf[128];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        char *end;
        double value = strtod(buf, &end);
        if (end != buf && value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("  Please enter a number between %.1f and %.1f.\n", min, max);
    }
}

static const char *letter_for(double gpa)
{
    if (gpa >= 3.7) return "A";
    if (gpa >= 3.3) return "B+";
    if (gpa >= 3.0) return "B";
    if (gpa >= 2.7) return "C+";
    if (gpa >= 2.3) return "C";
    if (gpa >= 2.0) return "D";
    return "F";
}

int main(void)
{
    printf("=== Grade Calculator ===\n");
    printf("Enter each course with its credit hours and grade points (0.0-4.0).\n\n");

    double count_value;
    if (!read_double("How many courses? ", 1, MAX_COURSES, &count_value))
        return 1;
    int count = (int)count_value;

    Course courses[MAX_COURSES];
    double total_credits = 0.0;
    double weighted_points = 0.0;

    for (int i = 0; i < count; i++) {
        printf("\nCourse %d name: ", i + 1);
        if (!fgets(courses[i].name, NAME_LEN, stdin)) return 1;
        courses[i].name[strcspn(courses[i].name, "\n")] = '\0';
        if (courses[i].name[0] == '\0')
            snprintf(courses[i].name, NAME_LEN, "Course %d", i + 1);

        if (!read_double("  Credit hours: ", 0.5, 12, &courses[i].credits))
            return 1;
        if (!read_double("  Grade points (0.0-4.0): ", 0.0, 4.0,
                         &courses[i].points))
            return 1;

        total_credits += courses[i].credits;
        weighted_points += courses[i].credits * courses[i].points;
    }

    double semester_gpa = weighted_points / total_credits;

    printf("\n%-24s %8s %8s\n", "Course", "Credits", "Points");
    printf("------------------------------------------\n");
    for (int i = 0; i < count; i++)
        printf("%-24s %8.1f %8.2f\n", courses[i].name, courses[i].credits,
               courses[i].points);
    printf("------------------------------------------\n");
    printf("Total credit hours: %.1f\n", total_credits);
    printf("Semester GPA: %.2f (%s)\n", semester_gpa,
           letter_for(semester_gpa));

    /* Optional: fold the semester into a previous cumulative GPA. */
    char answer[16];
    printf("\nCombine with a previous cumulative GPA? (y/n): ");
    if (fgets(answer, sizeof answer, stdin) &&
        (answer[0] == 'y' || answer[0] == 'Y')) {
        double prev_gpa, prev_credits;
        if (!read_double("Previous cumulative GPA (0.0-4.0): ", 0.0, 4.0,
                         &prev_gpa))
            return 1;
        if (!read_double("Previous total credit hours: ", 0.5, 500,
                         &prev_credits))
            return 1;

        double cumulative =
            (prev_gpa * prev_credits + weighted_points) /
            (prev_credits + total_credits);
        printf("New cumulative GPA: %.2f (%s) over %.1f credit hours\n",
               cumulative, letter_for(cumulative),
               prev_credits + total_credits);
    }

    return 0;
}
