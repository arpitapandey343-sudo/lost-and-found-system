#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100

// Structure to store item details
typedef struct {
    int id;
    char name[50];
    char category[30];
    char location[50];
    char date[20];
    char description[100];
    int status;
} Item;

Item lost[MAX], found[MAX];

int lostCount = 0;
int foundCount = 0;
int nextId = 1;

// Remove newline character
void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

// Safe string input
void inputString(char str[], int size) {
    fgets(str, size, stdin);
    removeNewline(str);
}

// Compare strings without case sensitivity
int sameText(char a[], char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

// Check whether a string contains another string
int containsIgnoreCase(char text[], char key[]) {
    int i, j;

    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; key[j] != '\0'; j++) {

            if (text[i + j] == '\0')
                break;

            if (tolower((unsigned char)text[i + j]) !=
                tolower((unsigned char)key[j]))
                break;
        }

        if (key[j] == '\0')
            return 1;
    }

    return key[0] == '\0';
}

// Load records from files
void loadRecords() {
    FILE *fp;

    fp = fopen("lost.dat", "rb");

    if (fp != NULL) {
        lostCount = fread(lost, sizeof(Item), MAX, fp);
        fclose(fp);
    }

    fp = fopen("found.dat", "rb");

    if (fp != NULL) {
        foundCount = fread(found, sizeof(Item), MAX, fp);
        fclose(fp);
    }

    for (int i = 0; i < lostCount; i++) {
        if (lost[i].id >= nextId)
            nextId = lost[i].id + 1;
    }

    for (int i = 0; i < foundCount; i++) {
        if (found[i].id >= nextId)
            nextId = found[i].id + 1;
    }
}

// Save records into files
void saveRecords() {
    FILE *fp;

    fp = fopen("lost.dat", "wb");

    if (fp != NULL) {
        fwrite(lost, sizeof(Item), lostCount, fp);
        fclose(fp);
    } else {
        printf("\nError saving lost records!");
    }

    fp = fopen("found.dat", "wb");

    if (fp != NULL) {
        fwrite(found, sizeof(Item), foundCount, fp);
        fclose(fp);
    } else {
        printf("\nError saving found records!");
    }
}

// Enter item details
void enterItem(Item *item) {

    item->id = nextId++;

    printf("\nEnter item name: ");
    inputString(item->name, sizeof(item->name));

    printf("Enter category: ");
    inputString(item->category, sizeof(item->category));

    printf("Enter location: ");
    inputString(item->location, sizeof(item->location));

    printf("Enter date (DD-MM-YYYY): ");
    inputString(item->date, sizeof(item->date));

    printf("Enter description: ");
    inputString(item->description,
                sizeof(item->description));

    item->status = 0;
}

// Report a lost item
void reportLost() {

    if (lostCount >= MAX) {
        printf("\nLost records are full!");
        return;
    }

    printf("\n===== REPORT LOST ITEM =====\n");

    enterItem(&lost[lostCount]);

    lostCount++;

    saveRecords();

    printf("\nLost item registered successfully!");
}

// Report a found item
void reportFound() {

    if (foundCount >= MAX) {
        printf("\nFound records are full!");
        return;
    }

    printf("\n===== REPORT FOUND ITEM =====\n");

    enterItem(&found[foundCount]);

    foundCount++;

    saveRecords();

    printf("\nFound item registered successfully!");
}

// Display item details
void displayItem(Item item) {

    printf("\n----------------------------");
    printf("\nID: %d", item.id);
    printf("\nName: %s", item.name);
    printf("\nCategory: %s", item.category);
    printf("\nLocation: %s", item.location);
    printf("\nDate: %s", item.date);
    printf("\nDescription: %s", item.description);

    printf("\nStatus: %s",
           item.status ? "Returned" : "Not Returned");

    printf("\n----------------------------\n");
}

// View all records
void viewRecords() {

    printf("\n========== LOST ITEMS ==========\n");

    if (lostCount == 0)
        printf("No lost records available.\n");

    for (int i = 0; i < lostCount; i++) {
        displayItem(lost[i]);
    }

    printf("\n========== FOUND ITEMS ==========\n");

    if (foundCount == 0)
        printf("No found records available.\n");

    for (int i = 0; i < foundCount; i++) {
        displayItem(found[i]);
    }
}

// Search items by name
void searchItems() {

    char key[50];
    int foundResult = 0;

    printf("\nEnter item name to search: ");
    inputString(key, sizeof(key));

    printf("\n========== SEARCH RESULTS ==========\n");

    for (int i = 0; i < lostCount; i++) {

        if (containsIgnoreCase(lost[i].name, key)) {

            printf("\nType: LOST");
            displayItem(lost[i]);

            foundResult = 1;
        }
    }

    for (int i = 0; i < foundCount; i++) {

        if (containsIgnoreCase(found[i].name, key)) {

            printf("\nType: FOUND");
            displayItem(found[i]);

            foundResult = 1;
        }
    }

    if (!foundResult) {
        printf("\nNo matching item found.");
    }
}

// Smart matching system
void smartMatching() {

    int matches = 0;

    printf("\n======= POSSIBLE MATCHES =======\n");

    for (int i = 0; i < lostCount; i++) {

        if (lost[i].status)
            continue;

        for (int j = 0; j < foundCount; j++) {

            if (found[j].status)
                continue;

            int nameMatch =
                sameText(lost[i].name, found[j].name);

            int categoryMatch =
                sameText(lost[i].category,
                         found[j].category);

            int locationMatch =
                sameText(lost[i].location,
                         found[j].location);

            if (nameMatch ||
                (categoryMatch && locationMatch)) {

                printf("\n*** POSSIBLE MATCH FOUND ***");

                printf("\nLost Item Details:");
                displayItem(lost[i]);

                printf("\nFound Item Details:");
                displayItem(found[j]);

                matches++;
            }
        }
    }

    if (matches == 0) {
        printf("\nNo possible matches found.");
    }

    printf("\nTotal possible matches: %d", matches);
}

// Update item status
void updateStatus() {

    int id, choice;
    int updated = 0;

    printf("\nEnter item ID: ");

    if (scanf("%d", &id) != 1) {
        printf("\nInvalid ID!");
        return;
    }

    printf("\n1. Lost Item");
    printf("\n2. Found Item");

    printf("\nSelect item type: ");

    if (scanf("%d", &choice) != 1) {
        printf("\nInvalid choice!");
        return;
    }

    if (choice == 1) {

        for (int i = 0; i < lostCount; i++) {

            if (lost[i].id == id) {
                lost[i].status = 1;
                updated = 1;
                break;
            }
        }
    }

    else if (choice == 2) {

        for (int i = 0; i < foundCount; i++) {

            if (found[i].id == id) {
                found[i].status = 1;
                updated = 1;
                break;
            }
        }
    }

    if (updated) {

        saveRecords();

        printf("\nItem status updated successfully!");
    }

    else {
        printf("\nInvalid ID or item type.");
    }
}

// Main function
int main() {

    int choice;

    loadRecords();

    do {

        printf("\n\n");
        printf("====================================\n");
        printf("       FINDIT MANAGEMENT SYSTEM     \n");
        printf("====================================\n");

        printf("\n1. Report Lost Item");
        printf("\n2. Report Found Item");
        printf("\n3. View All Records");
        printf("\n4. Search Items");
        printf("\n5. Smart Matching");
        printf("\n6. Update Item Status");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!");
            break;
        }

        getchar();

        switch (choice) {

            case 1:
                reportLost();
                break;

            case 2:
                reportFound();
                break;

            case 3:
                viewRecords();
                break;

            case 4:
                searchItems();
                break;

            case 5:
                smartMatching();
                break;

            case 6:
                updateStatus();
                break;

            case 7:
                saveRecords();
                printf("\nThank you for using FINDIT!");
                break;

            default:
                printf("\nInvalid choice! Try again.");
        }

    } while (choice != 7);

    return 0;
}
