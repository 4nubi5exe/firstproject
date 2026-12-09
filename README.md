# Grade Analysis in C++

An interactive console application for exploring how elementary algorithms work on a real dataset: one integer grade per student. The program accepts a group of up to 100 students, calculates its results, and lets the user compare different ways to process the same sequence. The interface and coursework report are in Romanian.

## Build and run

Use a C++17 compiler. From the repository root, on Linux or macOS:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o grade-analysis
./grade-analysis
```

On Windows with MinGW-w64 and PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o grade-analysis.exe
.\grade-analysis.exe
```

## Try the sample

Select **1** to enter a group. Enter **8** for its size, then enter the grades **7, 9, 5, 10, 4, 8, 6, 9**, one integer per prompt. Select **12** to display the summary. Its first nine lines are:

```text
Studenti: 8
Suma: 58
Media: 7.25
Minim: 4
Maxim: 10
Promovati: 7
Nepromovati: 1
Note de 10: 1
Suma notelor promovate: 54
```

Select **6** and enter **9** to obtain position **2** (the first match, counting from one). Select **7** with the same target to obtain frequency **2**. Select **0** to exit.

## Menu reference

| Option | Operation |
| --- | --- |
| 1–2 | Enter or replace a group, then display grades in input order and by position |
| 3–5 | Sum and mean, maximum and minimum, pass and fail counts |
| 6–7 | First linear-search match and occurrence count |
| 8 | Reverse the sequence using paired swaps |
| 9–10 | Sort ascending with bubble sort or descending with selection sort |
| 11 | Keep the first occurrence of each grade |
| 12 | Print the group summary and each student's classification |
| 13–14 | Copy the sequence or separate even and odd grades |
| 15 | Read another group, sort both copies, and merge the two ordered sequences |
| 0 | Exit |

## Implementation notes

Each grade must be an integer from 1 to 10. A grade of 5 passes. Malformed or out-of-range input triggers a new prompt. The group stays in memory until replaced or the program exits. Transformations return independent results, preserving the original student positions.

The algorithms are implemented as named functions in `main.cpp`. Linear search takes O(n) time in the worst case. Duplicate removal takes O(n) time using eleven Boolean slots indexed by grade. Both sorts take O(n²) time in the worst case. Merging already sorted vectors takes O(n + m) time, while menu option 15 also incurs the cost of sorting its two inputs.

## Files

- `main.cpp` — complete program, using only the C++ standard library.
- `docs/Analiza_notelor.pdf` — Romanian project report, including worked examples and test cases.
- `docs/Analiza_notelor.docx` — editable version of the report.
