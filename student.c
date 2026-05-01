#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// User-defined structure
struct Student {
    int rollNo;
    char name[50];
    float marks[3];
    float total;
};

// Function Prototypes
void addRecord();
void displayAll();
void generateRankList();

int main() {
    int choice;

    while (1) {
        printf("\n--- Student Marks Management System ---");
        printf("\n1. Add Student Record");
        printf("\n2. Display All Student Records");
        printf("\n3. Generate Rank List (Descending)");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayAll(); break;
            case 3: generateRankList(); break;
            case 4: exit(0);
            default: printf("\nInvalid choice! Please try again.\n");
        }
    }
    return 0;
}

void addRecord() {
    FILE *fp = fopen("students.dat", "ab"); // Open in Append Binary mode
    struct Student s;

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.rollNo);
    printf("Enter Name: ");
    scanf(" %[^\n]s", s.name); // Reads string with spaces
    
    s.total = 0;
    for (int i = 0; i < 3; i++) {
        printf("Enter marks for subject %d: ", i + 1);
        scanf("%f", &s.marks[i]);
        s.total += s.marks[i]; // Calculate total marks immediately
    }

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);
    printf("Record added successfully!\n");
}

void displayAll() {
    FILE *fp = fopen("students.dat", "rb"); // Open in Read Binary mode
    struct Student s;

    if (fp == NULL) {
        printf("\nNo records found. Please add a record first.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s %-10s %-10s\n", "Roll No", "Name", "Sub1", "Sub2", "Sub3", "Total");
    printf("--------------------------------------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        printf("%-10d %-20s %-10.2f %-10.2f %-10.2f %-10.2f\n", 
               s.rollNo, s.name, s.marks[0], s.marks[1], s.marks[2], s.total);
    }

    fclose(fp);
}

void generateRankList() {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s, temp;
    struct Student list[100]; // Array to hold records for sorting
    int count = 0;

    if (fp == NULL) {
        printf("\nNo records found to rank.\n");
        return;
    }

    // 1. Read all records into an array
    while (fread(&list[count], sizeof(struct Student), 1, fp)) {
        count++;
    }
    fclose(fp);

    // 2. Sort the array based on 'total' using Bubble Sort
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (list[j].total < list[j + 1].total) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    // 3. Display the sorted Rank List
    printf("\n--- RANK LIST (Descending Order) ---\n");
    printf("%-5s %-10s %-20s %-10s\n", "Rank", "Roll No", "Name", "Total Marks");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-10d %-20s %-10.2f\n", i + 1, list[i].rollNo, list[i].name, list[i].total);
    }
}