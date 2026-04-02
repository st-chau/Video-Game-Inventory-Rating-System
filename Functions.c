#include "Headers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Video_Game_Ratings { //define struct for the LL
    char name[50];              
    float rating;               
    int year;                   
    struct Video_Game_Ratings* next;
};

//GLOBAL VARIABLEA
struct Video_Game_Ratings* head = NULL; //track head of LL used in main and functions.c

int hw2_last_error = 0; //track last error in program

//standard swap function that swaps two nodes through selection sort
void swap_nodes(struct Video_Game_Ratings* a, struct Video_Game_Ratings* b) {
    char t_name[50];
    float t_rate;
    int t_year;

    strcpy(t_name, a->name); //temp store a 
    t_rate = a->rating;
    t_year = a->year;

    strcpy(a->name, b->name); //move b to a
    a->rating = b->rating;
    a->year = b->year;

    strcpy(b->name, t_name); //move temp to b
    b->rating = t_rate;
    b->year = t_year;
}


/* ---------------------------------------------------------------------------------- */
/* REQUIRED FUNCTIONS                               */
/* ---------------------------------------------------------------------------------- */

int* initialize_LL(void) { //initalizes empty linked list and returns head pointer (as NULL if its empty)
    
    //memory clean up insurance
    struct Video_Game_Ratings* current = head;
    while (current) {
        struct Video_Game_Ratings* next_node = current->next;
        free(current); //frees data if head already points to data
        current = next_node;
    }

    hw2_last_error = 0;
    return NULL; //resests head to NULL in main.c file
}

int* add_entry(void) { //adds singular entry to LL, returns head pointer (unchanged on error)  
    char new_name[50];
    float new_rating;
    int new_year;

    //user input for new game entry
    printf("\n--- Add Entry ---\n");
    printf("Enter game name (max 49 chars): ");
    scanf(" %[^\n]", new_name);

    //check for dupe names
    struct Video_Game_Ratings* temp = head;
    while (temp) {
        if (strcmp(temp->name, new_name) == 0) {
            printf("Error: Game already exists.\n");
            hw2_last_error = 1; //sets error code for duplicate, used for main option 8
            return (int*)head;
        }
        temp = temp->next;
    }

    printf("Enter rating (0.0 - 10.0): ");
    if (scanf("%f", &new_rating) != 1 || new_rating < 0 || new_rating > 10) {
        hw2_last_error = 2; //sets error code for an invalid rating, used for main option 8
        printf("Invalid rating. Enter a number between 0.0 and 10.0.\n");
        while (getchar() != '\n');
        return (int*)head;
    }
    printf("Enter release year: ");
    scanf("%d", &new_year);

    //malloc allocates memory size for new node
    struct Video_Game_Ratings* newNode = (struct Video_Game_Ratings*)malloc(sizeof(struct Video_Game_Ratings));
    if (!newNode) return (int*)head;

    //inserts new head at beginning
    strcpy(newNode->name, new_name);

    newNode->rating = new_rating;
    newNode->year = new_year;
    newNode->next = head;

    hw2_last_error = 0;
    return (int*)newNode;
}

int* sort_by_year(void) { //handles case 5 in main, sorts LL by year in ascending order

    struct Video_Game_Ratings *i, *j, *min;
    for (i = head; i; i = i->next) {
        min = i;
        for (j = i->next; j; j = j->next) {
            if (j->year < min->year) { //compares to find oldest year
                min = j;
            }
        }
        if (min != i) swap_nodes(i, min);
    }
    return (int*)head;
}

int* remove_entry(void) { //function removes entry from LL
/*
    Function either: 
    1) removes the first entry that matches a given name
    2) removes all invalid entries (ex. bad name or rating)

    Returns: head pointer (unchanged on error).
*/
    
    if (!head) return NULL;

    char target[50];
    printf("Enter name to remove: ");
    scanf(" %[^\n]", target);

    struct Video_Game_Ratings* current = head;
    struct Video_Game_Ratings* prev = NULL;

    while (current) { //block searches and destroys first node matching target name and returns head pointer
        if (strcmp(current->name, target) == 0) {
            if (!prev) head = current->next; //removes node for head
            else prev->next = current->next;
            
            free(current);
            printf("Entry removed.\n");
            return (int*)head;
        }
        prev = current;
        current = current->next;
    }

    printf("Entry not found.\n");
    return (int*)head;
}

int* sort_by_rating(void) {
    
    //selection sort uses swap_nodes to swap nodes' data
    struct Video_Game_Ratings *i, *j, *max;
    for (i = head; i; i = i->next) { 
        max = i;
        for (j = i->next; j; j = j->next) {
            if (j->rating > max->rating) {
                max = j;
            }
        }
        if (max != i) swap_nodes(i, max); //swap data if higher rating is found
    }
    return (int*)head;
}

int* sort_by_name(void) { //sort LL in ascending order (A-Z) and return head pointer
    struct Video_Game_Ratings *i, *j, *min;
    for (i = head; i; i = i->next) {
        min = i;
        for (j = i->next; j; j = j->next) {
            if (strcmp(j->name, min->name) < 0) {
                min = j;
            }
        }
        if (min != i) swap_nodes(i, min); //swap data if name is found earlier in the alphabet (using selection sort)
    }
    return (int*)head;
}

void display_linked_list(void) { 
    //displays LL in table showing head pointer address, each node's address, and name, rating, and year
    
    if (!head) {
        printf("\nEmpty list.\n");
        return;
    }

    printf("\n--- Linked List Display ---\n");
    printf("Head pointer address: %p\n", (void*)head);
    printf("----------------------------------------------------------------------------------\n");
    printf("%-4s %-16s %-16s %-20s %-8s %-4s\n", "Idx", "Node Addr", "Next Addr", "Name", "Rating", "Year");
    
    struct Video_Game_Ratings* current = head;
    int idx = 0;
    while (current) {
        printf("%-4d %-16p %-16p %-20s %-8.2f %-4d\n", 
               idx++, (void*)current, (void*)current->next, current->name, current->rating, current->year);
        current = current->next;
    }
    printf("----------------------------------------------------------------------------------\n");
}