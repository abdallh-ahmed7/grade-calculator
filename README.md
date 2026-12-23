# Grade Calculator

A small GPA calculator written in C. Enter each course with its credit
hours and mark out of 100 (pass mark 50) and it prints a summary table
and your semester GPA. It can also combine the semester with a previous
cumulative GPA to show your new cumulative GPA.

## Marks-to-points conversion

Marks are converted with the common Egyptian credit-hour scale used by
several Faculties of Computers and Information bylaws (e.g. Suez
University FCI 2019, Kafrelsheikh University FCI):

| Mark | Grade | Points |
| --- | --- | --- |
| 90–100 | A+ | 4.0 |
| 85–<90 | A | 3.7 |
| 80–<85 | B+ | 3.3 |
| 75–<80 | B | 3.0 |
| 70–<75 | C+ | 2.7 |
| 65–<70 | C | 2.4 |
| 60–<65 | D+ | 2.0 |
| 50–<60 | D | 1.7 |
| below 50 | F | 0.0 |

GPA = sum(grade points × credit hours) ÷ sum(credit hours).

## Build and run

```bash
gcc -std=c11 -Wall -Wextra -o grade_calculator grade_calculator.c
./grade_calculator
```

## Example

```
=== Grade Calculator ===
Enter each course with its credit hours and mark out of 100 (pass mark 50).

How many courses? 3

Course 1 name: Databases
  Credit hours: 3
  Mark (0-100): 87

Course 2 name: Logic Design
  Credit hours: 3
  Mark (0-100): 92

Course 3 name: Data Communication
  Credit hours: 2
  Mark (0-100): 82

Course                    Credits     Mark  Grade   Points
----------------------------------------------------------
Databases                     3.0     87.0      A     3.70
Logic Design                  3.0     92.0     A+     4.00
Data Communication            2.0     82.0     B+     3.30
----------------------------------------------------------
Total credit hours: 8.0
Semester GPA: 3.71 (A)
```

## Notes

- The conversion table is documented in a comment at the top of
  `grade_calculator.c`; edit `points_for` if your faculty uses another.
- Invalid input is rejected and asked again instead of crashing.
- No dependencies beyond a C compiler.
