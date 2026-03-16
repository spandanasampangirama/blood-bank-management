#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "donors.csv"
#define MAX_NAME 100
#define MAX_BLOOD 4
#define MAX_CONTACT 15

typedef struct {
    int id;
    char name[MAX_NAME];
    int age;
    char bloodType[MAX_BLOOD];
    char contact[MAX_CONTACT];
} Donor;

// Function Prototypes
void addDonor();
void deleteDonor(int);
void displayDonors();
void filterDonorsByBloodType(const char*);
void checkBloodSupply();

int main() {
    int choice, id;
    char bloodType[MAX_BLOOD];

    while (1) {
        printf("\n*** Blood Bank Management System ***\n");
        printf("1. Add Donor\n2. Delete Donor\n3. Display Donors\n4. Filter by Blood Type\n5. Check Blood Supply\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                addDonor();
                break;
            case 2:
                printf("Enter Donor ID to delete: ");
                scanf("%d", &id);
                deleteDonor(id);
                break;
            case 3:
                displayDonors();
                break;
            case 4:
                printf("Enter Blood Type to filter (A+/O-/etc.): ");
                scanf("%s", bloodType);
                filterDonorsByBloodType(bloodType);
                break;
            case 5:
                checkBloodSupply();
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

void addDonor() {
    FILE *fp = fopen(FILE_NAME, "a");
    Donor d;

    if (!fp) {
        perror("Unable to open file");
        return;
    }

    printf("Enter Donor ID: ");
    scanf("%d", &d.id);
    getchar();
    printf("Enter Name: ");
    fgets(d.name, MAX_NAME, stdin);
    d.name[strcspn(d.name, "\n")] = '\0';
    printf("Enter Age: ");
    scanf("%d", &d.age);
    printf("Enter Blood Type (e.g., A+, O-): ");
    scanf("%s", d.bloodType);
    printf("Enter Contact Number: ");
    scanf("%s", d.contact);

    fprintf(fp, "%d,%s,%d,%s,%s\n", d.id, d.name, d.age, d.bloodType, d.contact);
    fclose(fp);
    printf("Donor added successfully.\n");
}

void deleteDonor(int id) {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.csv", "w");
    Donor d;
    int found = 0;
    char line[256];

    if (!fp || !temp) {
        perror("Error opening file");
        return;
    }
    if (fgets(line, sizeof(line), fp)) {
        fputs(line, temp);
    }

    while (fgets(line, sizeof(line), fp)) {
        int t_id;
        sscanf(line, "%d,%[^,],%d,%[^,],%s", &d.id, d.name, &d.age, d.bloodType, d.contact);
        if (d.id != id) {
            fputs(line, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);
    remove(FILE_NAME);
    rename("temp.csv", FILE_NAME);

    if (found)
        printf("Donor deleted successfully.\n");
    else
        printf("Donor ID not found.\n");
}

void displayDonors() {
    FILE *fp = fopen(FILE_NAME, "r");
    Donor d;
    char line[256];

    if (!fp) {
        perror("Unable to open file");
        return;
    }
    fgets(line, sizeof(line), fp);
    printf("\n%-5s %-20s %-5s %-5s %-15s\n", "ID", "Name", "Age", "BT", "Contact");
    printf("--------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%[^,],%d,%[^,],%s", &d.id, d.name, &d.age, d.bloodType, d.contact);
        printf("%-5d %-20s %-5d %-5s %-15s\n", d.id, d.name, d.age, d.bloodType, d.contact);
    }

    fclose(fp);
}

void filterDonorsByBloodType(const char* type) {
    FILE *fp = fopen(FILE_NAME, "r");
    Donor d;
    char line[256];
    int found = 0;

    if (!fp) {
        perror("Unable to open file");
        return;
    }
    fgets(line, sizeof(line), fp);
    printf("\nDonors with blood type %s:\n", type);
    printf("%-5s %-20s %-5s %-5s %-15s\n", "ID", "Name", "Age", "BT", "Contact");

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%[^,],%d,%[^,],%s", &d.id, d.name, &d.age, d.bloodType, d.contact);
        if (strcmp(d.bloodType, type) == 0) {
            printf("%-5d %-20s %-5d %-5s %-15s\n", d.id, d.name, d.age, d.bloodType, d.contact);
            found = 1;
        }
    }

    if (!found) printf("No donors found with this blood type.\n");

    fclose(fp);
}

void checkBloodSupply() {
    FILE *fp = fopen(FILE_NAME, "r");
    Donor d;
    char line[256];
    int countA = 0, countB = 0, countO = 0, countAB = 0;

    if (!fp) {
        perror("Unable to open file");
        return;
    }
    fgets(line, sizeof(line), fp);
    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%[^,],%d,%[^,],%s", &d.id, d.name, &d.age, d.bloodType, d.contact);

        if (strncmp(d.bloodType, "A", 1) == 0) countA++;
        else if (strncmp(d.bloodType, "B", 1) == 0) countB++;
        else if (strncmp(d.bloodType, "O", 1) == 0) countO++;
        else if (strncmp(d.bloodType, "AB", 2) == 0) countAB++;
    }

    printf("\nBlood Supply Status:\n");
    printf("A group: %d donor(s) %s\n", countA, countA < 2 ? "(SHORTAGE!)" : "");
    printf("B group: %d donor(s) %s\n", countB, countB < 2 ? "(SHORTAGE!)" : "");
    printf("O group: %d donor(s) %s\n", countO, countO < 2 ? "(SHORTAGE!)" : "");
    printf("AB group: %d donor(s) %s\n", countAB, countAB < 2 ? "(SHORTAGE!)" : "");

    fclose(fp);
}