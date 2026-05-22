#  C++ Bank Client Management System


##  Overview
A fully functional CRUD (Create, Read, Update, Delete) banking management system built entirely from scratch in C++. 

To deeply understand how data storage works under the hood, this project utilizes pure C++ File I/O (`ifstream` / `ofstream`) to build a persistent, custom text-based database, rather than relying on pre-built external libraries.

##  Features
* **Add Clients:** Dynamically accepts user input and appends it to a secure local text file.
* **Show Clients:** Reads the database, parses the custom string delimiters, and displays the data in a dynamically aligned UI table using `<iomanip>`.
* **Find Clients:** Scans the database using a custom search algorithm to find specific Account Numbers.
* **Update / Delete Clients:** Safely extracts the database into a vector, modifies or removes the target string, and rewrites the database cleanly without corrupting the file structure.

##  Tech Stack & Concepts Mastered
* **Language:** C++ (Standard Library)
* **Data Structures:** `std::vector`, `struct`, arrays
* **File I/O:** Buffer management, `ios::app`, `ios::in`, `ios::out`
* **String Manipulation:** Custom delimiter parsing (`substr()`, `find()`, `erase()`)
* **Control Flow:** State management, early returns, infinite `do-while` loops

##  What I Learned
Building this project taught me how a computer actually handles persistent memory. I learned why buffer management is critical, how to safely read and rewrite files without destroying data, and how to modularize logic to separate the User Interface from the Backend Database mechanics.
