# Grade Calculator

A small GPA calculator written in C. Enter each course with its credit
hours and grade points (0.0–4.0 scale) and it prints a summary table and
your semester GPA. It can also combine the semester with a previous
cumulative GPA to show your new cumulative GPA.

## Build and run

```bash
gcc -std=c11 -Wall -Wextra -o grade_calculator grade_calculator.c
./grade_calculator
```

## Example

```
=== Grade Calculator ===
Enter each course with its credit hours and grade points (0.0-4.0).

How many courses? 3

Course 1 name: Databases
  Credit hours: 3
  Grade points (0.0-4.0): 3.7

Course 2 name: Logic Design
  Credit hours: 3
  Grade points (0.0-4.0): 4.0

Course 3 name: Data Communication
  Credit hours: 2
  Grade points (0.0-4.0): 3.3

Course                    Credits   Points
------------------------------------------
Databases                     3.0     3.70
Logic Design                  3.0     4.00
Data Communication            2.0     3.30
------------------------------------------
Total credit hours: 8.0
Semester GPA: 3.71 (A)
```

## Notes

- Grade points are entered directly, so it works with any university's
  letter-to-points table.
- Invalid input is rejected and asked again instead of crashing.
- No dependencies beyond a C compiler.
