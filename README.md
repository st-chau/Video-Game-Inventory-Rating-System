//Video Game Inventory & Rating System

This project is a local server-side management system designed to store, organize, and rate video games using Selection Sort/Shell Sort.

Setup:
1. Navigate to project directory and run: gcc -o game_manager main.c linkedlist.c functions.c
2. After compiling run either: game_manager.exe (Windows) or ./game_manager (Linux/Mac)

How to Use:
1. Start by selecting Option 1 to initialize 
2. Use Option 2 to input Game Name, Rating, and Year. The system will reject names that already exist.
3. Choose from Options 4, 5, or 6 to reorder the list. The program will display the memory address of the new head node after sorting.
4. Use Option 7 to see a formatted table of your games, including their current memory addresses and the address of the next node in the sequence.
5. Use Option 9 to exit program.
