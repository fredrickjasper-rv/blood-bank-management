#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store donor details
struct Donor {
    int id;
    char name[30];
    char bloodGroup[5];
    int age;
    char contact[15];
};

// Function declarations
void registerDonor();
void searchByBloodGroup();

int main() {
    int choice;

    while (1) {
        printf("\n====== BLOOD BANK MANAGEMENT SYSTEM ======\n");
        printf("1. Register Donor\n");
        printf("2. Search Donor by Blood Group\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerDonor();
                break;
            case 2:
                searchByBloodGroup();
                break;
            case 3:
                printf("Thank you for using Blood Bank System.\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

// Function to register donor (CSV file)
void registerDonor() {
    struct Donor d;
    FILE *fp;

    // Open CSV file in append mode
    fp = fopen("donors.csv", "a");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    printf("\n--- Donor Registration ---\n");
    printf("Enter Donor ID: ");
    scanf("%d", &d.id);

    printf("Enter Name: ");
    scanf(" %[^\n]", d.name);

    printf("Enter Blood Group (A+, O-, etc): ");
    scanf("%s", d.bloodGroup);

    printf("Enter Age: ");
    scanf("%d", &d.age);

    printf("Enter Contact Number: ");
    scanf("%s", d.contact);

    // Write data in CSV format
    fprintf(fp, "%d,%s,%s,%d,%s\n",
            d.id, d.name, d.bloodGroup, d.age, d.contact);

    fclose(fp);

    printf("Donor registered successfully (saved in donors.csv)!\n");
}

// Function to search donor by blood group from CSV
void searchByBloodGroup() {
    struct Donor d;
    FILE *fp;
    char bg[5];
    int found = 0;

    fp = fopen("donors.csv", "r");
    if (fp == NULL) {
        printf("No donor records found!\n");
        return;
    }

    printf("\nEnter Blood Group to Search: ");
    scanf("%s", bg);

    printf("\n--- Matching Donors ---\n");

    while (fscanf(fp, "%d,%[^,],%[^,],%d,%s",
                  &d.id, d.name, d.bloodGroup,
                  &d.age, d.contact) != EOF) {

        if (strcmp(d.bloodGroup, bg) == 0) {
            printf("\nID: %d", d.id);
            printf("\nName: %s", d.name);
            printf("\nBlood Group: %s", d.bloodGroup);
            printf("\nAge: %d", d.age);
            printf("\nContact: %s\n", d.contact);
            found = 1;
        }
    }

    if (!found) {
        printf("No donors found with blood group %s\n", bg);
    }

    fclose(fp);
}
