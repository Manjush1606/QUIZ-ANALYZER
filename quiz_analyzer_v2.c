#include <stdio.h>
#include <string.h>

#define MAX_PARTICIPANTS 50

// Structure to hold participant data
struct Participant {
    char name[50];
    int score;
    float time_taken;
};

// Global array, count, and a flag to check if sorted by name
struct Participant results[MAX_PARTICIPANTS];
int count = 0;
int isSortedByName = 0; // 0 for false, 1 for true

// Function prototypes
void addParticipant();
void sortByName();
void binarySearchByName();
void sortByScore();
void sortByTime();
void displayAll();
void swap(struct Participant *a, struct Participant *b);

int main() {
    int choice;

    while (1) {
        printf("\n--- Quiz Result Analyzer Menu ---\n");
        printf("1. Add Participant Result\n");
        printf("2. Sort by Name (Needed for Binary Search)\n");
        printf("3. Search by Name (Binary Search)\n");
        printf("4. Display Results Sorted by Score\n");
        printf("5. Display Results Sorted by Time\n");
        printf("6. Display All Results\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character

        switch (choice) {
            case 1:
                addParticipant();
                break;
            case 2:
                sortByName();
                break;
            case 3:
                binarySearchByName();
                break;
            case 4:
                sortByScore();
                displayAll();
                break;
            case 5:
                sortByTime();
                displayAll();
                break;
            case 6:
                printf("\n--- All Participant Results ---\n");
                displayAll();
                break;
            case 7:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice. Please enter a number between 1 and 7.\n");
        }
    }
    return 0;
}

// Function to add a new participant
void addParticipant() {
    if (count >= MAX_PARTICIPANTS) {
        printf("Cannot add more participants. The list is full.\n");
        return;
    }

    printf("Enter participant name: ");
    fgets(results[count].name, sizeof(results[count].name), stdin);
    results[count].name[strcspn(results[count].name, "\n")] = '\0';

    printf("Enter score: ");
    scanf("%d", &results[count].score);

    printf("Enter time taken (in seconds): ");
    scanf("%f", &results[count].time_taken);
    getchar();

    count++;
    isSortedByName = 0; // New data added, so the list is no longer sorted by name
    printf("Participant added successfully. Please re-sort by name before searching.\n");
}

// Function to swap two Participant structures
void swap(struct Participant *a, struct Participant *b) {
    struct Participant temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort results by name (alphanumerically) using Bubble Sort
void sortByName() {
    if (count < 2) {
        printf("Not enough participants to sort.\n");
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(results[j].name, results[j + 1].name) > 0) {
                swap(&results[j], &results[j + 1]);
            }
        }
    }
    isSortedByName = 1;
    printf("\nResults sorted by name. Ready for binary search.\n");
}


// Function to perform a binary search by name
void binarySearchByName() {
    if (!isSortedByName) {
        printf("Error: The list must be sorted by name before using binary search.\n");
        printf("Please select option 2 from the menu first.\n");
        return;
    }
    
    char search_name[50];
    printf("Enter the name to search for: ");
    fgets(search_name, sizeof(search_name), stdin);
    search_name[strcspn(search_name, "\n")] = '\0';

    int low = 0, high = count - 1, found = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(results[mid].name, search_name);

        if (cmp == 0) {
            printf("\n--- Participant Found ---\n");
            printf("Name: %s, Score: %d, Time: %.2fs\n", results[mid].name, results[mid].score, results[mid].time_taken);
            found = 1;
            break;
        }
        if (cmp < 0) { // results[mid].name is smaller than search_name
            low = mid + 1;
        } else { // results[mid].name is larger than search_name
            high = mid - 1;
        }
    }

    if (!found) {
        printf("Participant with name '%s' not found.\n", search_name);
    }
}


// Function to sort results by score (descending) using Bubble Sort
void sortByScore() {
    if (count < 2) return;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (results[j].score < results[j + 1].score) {
                swap(&results[j], &results[j + 1]);
            }
        }
    }
    isSortedByName = 0; // This sort disrupts the name-sorted order
    printf("\nResults sorted by score (highest first).\n");
}


// Function to sort results by time (ascending) using Bubble Sort
void sortByTime() {
    if (count < 2) return;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (results[j].time_taken > results[j + 1].time_taken) {
                swap(&results[j], &results[j + 1]);
            }
        }
    }
    isSortedByName = 0; // This sort disrupts the name-sorted order
    printf("\nResults sorted by time (fastest first).\n");
}

// Function to display all participant results
void displayAll() {
    if (count == 0) {
        printf("No results to display.\n");
        return;
    }

    printf("------------------------------------------\n");
    printf("%-20s %-10s %-10s\n", "Name", "Score", "Time (s)");
    printf("------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-10d %-10.2f\n", results[i].name, results[i].score, results[i].time_taken);
    }
    printf("------------------------------------------\n");
}