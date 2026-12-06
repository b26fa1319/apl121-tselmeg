# Weather Diary - Test Report

- Subject: APL121
- Assignment: 2
- Topic: 13 - Weather Diary
- Test date: 2026-12-06

## Test environment

- Operating system: macOS
- Editor: Visual Studio Code
- Language: C (C11)
- Compiler: GCC command

## Test cases

| ID | Test | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| T01 | Load data | Start program | Load 4 records | Loaded records: 4 | PASS |
| T02 | Search existing date | 3, 2026-12-06 | Find record | Record found: -20 C, 3 m/s, Clear | PASS |
| T03 | Search missing date | 3, 2026-12-01 | Date not found | Date not found! | PASS |
| T04 | Sort temperature | 4 | Ascending order | -35, -25, -20, -10 | PASS |
| T05 | Monthly average | 6, 2026-12 | -22.5 C | -22.5 C, 4 days | PASS |
| T06 | Invalid menu choice | 99 | Reject invalid choice | Invalid choice! | PASS |
| T07 | Save data | 7 | Save 4 records | Saved records: 4 | PASS |
| T08 | Fahrenheit conversion | -20 C | -4 F | -4.0 F | PASS |
| T09 | Exit and auto-save | 0 | Save data and exit | Data saved successfully! Goodbye! | PASS |

## Compilation

gcc -std=c11 -Wall -Wextra -pedantic bd2/main.c -o /tmp/weather_diary

## Conclusion

All 13 documented test cases passed.
The program compiled without errors or warnings.
Tests were performed using a temporary copy of the
weather data file to protect the original data.

## Additional test cases

| ID | Test | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| T10 | Add new day | 2026-12-07, -15 C, 2 m/s, Clear | Add fifth record | Saved records: 5 | PASS |
| T11 | Show all days | 2 | Display 5 records | All 5 records displayed | PASS |
| T12 | Top 3 coldest days | 5 | -35, -25, -20 C | -35, -25, -20 C | PASS |
| T13 | Save and reload | Exit, restart, search 2026-12-07 | Load 5 records and find new date | Loaded records: 5, Record found! | PASS |

## Final result

Total tests: 13
Passed: 13
Failed: 0

All tests were performed successfully using
a temporary copy of the original data file.
