# Technical Debt: v1.0

Code issues that do not affect users immediately but make the code harder to maintain or extend on.

- `main.cpp` holds all menu and UI logic and is over 1,000 lines long, not easy to read.
- There is commented out code like the view waitlist menu option in `main.cpp`.
- There is duplicated code that can be consolidated into one function or helper.
- Appointments have no save and load methods and do not save to csv.
- Name and phone search check each record and re-sort all IDs on every search. ID lookup is constant due to unordered_map container.