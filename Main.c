#include "Functions.c"
#include <stdio.h>
#include <stdlib.h>

/* ------------------------------- main ------------------------------- */
int main() {
	int choice = 0;

	/* Start with a known empty list */
	head = (struct Video_Game_Ratings*)initialize_LL();

	while (choice != 9) {
        printf("\n================ VIDEO GAME RATINGS (Linked List) ================\n");
        printf("1) Initialize / Reset linked list (clears all entries)\n");
        printf("2) Add an entry\n");
        printf("3) Remove entry (by name)\n");
        printf("4) Sort by name (A-Z)  [Selection Sort]\n");
        printf("5) Sort by year        [Selection Sort]\n");
        printf("6) Sort by rating      [Selection Sort]\n");
        printf("7) Display linked list (shows addresses)\n");
        printf("8) Show last error code\n");
        printf("9) Exit\n");
        printf("==================================================================\n");
        printf("Enter choice (1-9): ");
        
		// handles fail case if non-integer input is given (flushes out input buffer and reruns loop)
        if (scanf("%d", &choice) != 1) {
			printf("Invalid input. Enter a number between 1 and 9.\n");
            while (getchar() != '\n');
            continue;
        }

		switch (choice) {
            case 1: head = (struct Video_Game_Ratings*)initialize_LL(); break;
            case 2: head = (struct Video_Game_Ratings*)add_entry(); break;
            case 3: head = (struct Video_Game_Ratings*)remove_entry(); break;
            case 4: head = (struct Video_Game_Ratings*)sort_by_name(); break;
            case 5: head = (struct Video_Game_Ratings*)sort_by_year(); break;
            case 6: head = (struct Video_Game_Ratings*)sort_by_rating(); break;
			case 7: display_linked_list(); break;
			case 8: printf("Last error code: %d\n", hw2_last_error); break;
			case 9: printf("Exiting...\n"); break;
			default: printf("Invalid option.\n");
		}
    }

    initialize_LL(); //before exiting, free all memory and resets list to empty (head = NULL)
}