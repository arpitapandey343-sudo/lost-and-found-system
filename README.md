# lost-and-found-system

## About the Project

The Lost & Found Intelligent Matching System is a console-based application developed using the C programming language.

The main purpose of this project is to help people identify and recover lost belongings by matching lost-item reports with found-item reports.

It uses a weighted similarity algorithm to compare item descriptions, categories, locations, and dates.



## Features

- Register lost items.
- Register found items.
- View all registered records.
- Intelligent matching between lost and found items.
- Calculate matching percentages.
- Rank possible matches.
- Search items by name, category, or location.
- Mark items as recovered.
- Display system statistics.
- Validate dates and user inputs.

## Technologies Used

- Programming Language: C
- Standard: C99
- Compiler: GCC / Online C Compiler
- Data Structures: Structures and Arrays
- Algorithms: String Matching, Weighted Scoring, Bubble Sort

## Matching Algorithm

The system calculates a matching score using four parameters:

Parameter| Weight
Description similarity| 40%
Category similarity| 25%
Location similarity| 20%
Date proximity| 15%

The highest-scoring matches are displayed first.




Future Improvements

- Permanent storage using file handling.
- Database integration.
- Graphical user interface.
- More advanced description matching.
- Multiple-user support.
- Secure ownership verification.

### Author

Arpita Pandey 
