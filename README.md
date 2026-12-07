# Student Internship Application Tracker

A menu-driven C++ console application for managing student internship
applications. It accepts applicant details, calculates scores according
to the selected application category, displays ranked shortlists,
identifies students who meet the selection threshold, and saves
application records to a text file.

## Features

-   Accepts details for up to 100 applicants in one run.
-   Supports three application categories:
    -   **Technical**
    -   **Research**
    -   **Industry**
-   Calculates a weighted score for each valid application.
-   Displays all applications.
-   Displays ranked shortlists by category or across all categories.
-   Lists shortlisted students with ranks.
-   Saves application records to `applications.txt`.

## Scoring System

The total score is calculated using the applicant's marks (out of 100),
number of projects, and interview rating (out of 10).

  Application type     Marks weight   Projects weight   Interview weight
  ------------------ -------------- ----------------- ------------------
  Technical                     30%               40%                30%
  Research                      40%               40%                20%
  Industry                      30%               20%                50%

The formulas implemented in the program are:

-   **Technical:**
    `(marks × 0.30) + (projects × 10 × 0.40) + (interview rating × 10 × 0.30)`
-   **Research:**
    `(marks × 0.40) + (projects × 10 × 0.40) + (interview rating × 10 × 0.20)`
-   **Industry:**
    `(marks × 0.30) + (projects × 10 × 0.20) + (interview rating × 10 × 0.50)`

Students with a total score of **70 or above** appear in the
selected-students list. Shortlists are sorted by score in descending
order.

## Requirements

-   A C++ compiler that supports C++11 or later.
-   A terminal or command prompt.

## Build and Run

Save the source file as `Internship Tracker.cpp`, then compile it with:

``` bash
g++ -std=c++11 "Internship Tracker.cpp" -o internship_tracker
```

Run the program:

``` bash
./internship_tracker
```

On Windows with MinGW, run:

``` bash
internship_tracker.exe
```

## How to Use

1.  Start the program.
2.  Enter the number of applicants (from 1 to 100).
3.  For each applicant, enter:
    -   Applicant ID
    -   Applicant name
    -   Marks out of 100
    -   Number of projects
    -   Interview rating out of 10
    -   Application type (1 for Technical, 2 for Research, or 3 for
        Industry)
4.  After the applications are processed, use the menu:

    Option Action
  -------- -------------------------------------------
         1 Display all applications
         2 Show the Technical shortlist
         3 Show the Research shortlist
         4 Show the Industry shortlist
         5 Show the overall ranked shortlist
         6 Display shortlisted students (score ≥ 70)
         7 Save application records to a file
         8 Exit

## Input Validation

The program checks that:

-   The applicant count is between 1 and 100.
-   Marks are between 0 and 100.
-   The number of projects is not negative.
-   The interview rating is between 0 and 10.
-   The selected application type is 1, 2, or 3.

An applicant with invalid details or an invalid application type is
skipped.

## Output File

Selecting **Save applications to file** writes the application ID, name,
category, and calculated score to `applications.txt` in the program's
current working directory. The file is overwritten when the save option
is used again.

## Project Structure

``` text
.
├── Internship Tracker.cpp
└── README.md
```

## Implementation Notes

-   The project uses an abstract base class, `Application`, with derived
    classes for Technical, Research, and Industry applications.
-   Polymorphism is used to calculate category-specific scores and
    display application types.
-   `InternshipCell` manages the application records and shortlist
    operations.
-   Application records are held in memory during the program run. The
    text file is written only when the save option is selected; the
    program does not load saved records on startup.
-   The program uses a fixed capacity of 100 application pointers.

## Possible Future Improvements

-   Add persistent loading of previously saved applications.
-   Add stronger handling for non-numeric input.
-   Prevent duplicate applicant IDs.
-   Allow applicants to be added after the initial entry stage.
-   Store records in a structured format such as CSV.
