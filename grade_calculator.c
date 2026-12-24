/*
 * Grade Calculator — GPA calculator in C
 *
 * Calculates a semester GPA from courses (credit hours + marks out of
 * 100, pass mark 50), and optionally combines it with a previous
 * cumulative GPA to show the new cumulative GPA.
 *
 * Marks-to-points conversion: the common Egyptian credit-hour scale
 * used by several Faculties of Computers and Information bylaws
 * (e.g. Suez University FCI 2019, Kafrelsheikh University FCI):
 *   90-100  A+  4.0      70-<75  C+  2.7
 *   85-<90  A   3.7      65-<70  C   2.4
 *   80-<85  B+  3.3      60-<65  D+  2.0
 *   75-<80  B   3.0      50-<60  D   1.7
 *   below 50     F   0.0
 * GPA = sum(grade points x credit hours) / sum(credit hours).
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
    double marks;  /* course mark, 0 to 100 */
    double points; /* grade points converted from marks, 0.0 to 4.0 */
} Course;

/* Consume the rest of the current input line (after a too-long fgets). */
static void discard_rest_of_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Read a whole line and parse a double from it. Returns 1 on success.
   Trailing junk ("3abc") is rejected, not silently ignored. */
static int read_double(const char *prompt, double min, double max, double *out)
{
    char buf[128];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        if (!strchr(buf, '\n')) discard_rest_of_line();
        char *end;
        double value = strtod(buf, &end);
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
            end++;
        if (end != buf && *end == '\0' && value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("  Please enter a number between %.1f and %.1f.\n", min, max);
    }
}

/* Read a whole number in [min, max]. "3.9" is rejected with a message,
   never silently truncated to 3. Returns 1 on success. */
static int read_int(const char *prompt, int min, int max, int *out)
{
    char buf[128];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        if (!strchr(buf, '\n')) discard_rest_of_line();
        char *end;
        long value = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
            end++;
        if (end != buf && *end == '\0' && value >= min && value <= max) {
            *out = (int)value;
            return 1;
        }
        printf("  Please enter a whole number between %d and %d.\n", min, max);
    }
}

/* Convert a mark out of 100 to grade points (see scale at the top). */
static double points_for(double marks)
{
    if (marks >= 90) return 4.0;
    if (marks >= 85) return 3.7;
    if (marks >= 80) return 3.3;
    if (marks >= 75) return 3.0;
    if (marks >= 70) return 2.7;
    if (marks >= 65) return 2.4;
    if (marks >= 60) return 2.0;
    if (marks >= 50) return 1.7;
    return 0.0;
}

static const char *letter_for_marks(double marks)
{
    if (marks >= 90) return "A+";
    if (marks >= 85) return "A";
    if (marks >= 80) return "B+";
    if (marks >= 75) return "B";
    if (marks >= 70) return "C+";
    if (marks >= 65) return "C";
    if (marks >= 60) return "D+";
    if (marks >= 50) return "D";
    return "F";
}

static const char *letter_for(double gpa)
{
    if (gpa >= 3.7) return "A";
    if (gpa >= 3.3) return "B+";
    if (gpa >= 3.0) return "B";
    if (gpa >= 2.7) return "C+";
    if (gpa >= 2.4) return "C";
    if (gpa >= 2.0) return "D+";
    if (gpa >= 1.7) return "D";
    return "F";
}

int main(void)
{
    printf("=== Grade Calculator ===\n");
    printf("Enter each course with its credit hours and mark out of 100 (pass mark 50).\n\n");

    int count;
    if (!read_int("How many courses? ", 1, MAX_COURSES, &count))
        return 1;

    Course courses[MAX_COURSES];
    double total_credits = 0.0;
    double weighted_points = 0.0;

    for (int i = 0; i < count; i++) {
        printf("\nCourse %d name: ", i + 1);
        if (!fgets(courses[i].name, NAME_LEN, stdin)) return 1;
        /* A name longer than the buffer leaves its tail in stdin; throw
           the tail away so it is not read as the credit-hours answer. */
        if (!strchr(courses[i].name, '\n')) discard_rest_of_line();
        courses[i].name[strcspn(courses[i].name, "\n")] = '\0';
        if (courses[i].name[0] == '\0')
            snprintf(courses[i].name, NAME_LEN, "Course %d", i + 1);

        if (!read_double("  Credit hours: ", 0.5, 12, &courses[i].credits))
            return 1;
        if (!read_double("  Mark (0-100): ", 0.0, 100.0,
                         &courses[i].marks))
            return 1;
        courses[i].points = points_for(courses[i].marks);

        total_credits += courses[i].credits;
        weighted_points += courses[i].credits * courses[i].points;
    }

    double semester_gpa = weighted_points / total_credits;

    printf("\n%-24s %8s %8s %6s %8s\n", "Course", "Credits", "Mark",
           "Grade", "Points");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < count; i++)
        printf("%-24s %8.1f %8.1f %6s %8.2f\n", courses[i].name,
               courses[i].credits, courses[i].marks,
               letter_for_marks(courses[i].marks), courses[i].points);
    printf("----------------------------------------------------------\n");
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
