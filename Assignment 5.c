#include <stdio.h>  // Standard input/output library for printf, scanf, fopen, fprintf, fgets, fclose

int main() {
    int n = 3;          // Total number of student records to collect and store
    int rollNo;         // Integer variable to hold each student's roll number
    char name[50];      // Character array (string) to hold a single-word name up to 49 chars + '\0'
    float marks;        // Floating-point variable to store marks with decimal precision

    // --- STEP 1: OPEN FILE AND WRITE MULTIPLE RECORDS ---
    // fopen() opens "class_records.txt" in write mode ("w"); creates it if missing or clears existing content
    FILE *file = fopen("class_records.txt", "w");

    // Always verify the file pointer is not NULL before attempting to write
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return 1;       // Return non-zero exit code to signal an error
    }

    printf("--- Enter Details for %d Students ---\n", n);

    // Loop n times to gather details for 3 distinct students
    for (int i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);

        // Read student roll number from keyboard; '&' passes the variable's memory address
        printf("Enter Roll Number: ");
        scanf("%d", &rollNo);

        // Read student name (array name already decays to a pointer, so no '&' needed)
        printf("Enter Name: ");
        scanf("%s", name);

        // Read student marks as a floating-point number
        printf("Enter Marks: ");
        scanf("%f", &marks);

        // fprintf() writes formatted text directly to the open file stream instead of the terminal
        fprintf(file, "Roll: %d | Name: %s | Marks: %.2f\n", rollNo, name, marks);
    }

    // fclose() flushes buffered output to disk and safely releases the file handle
    fclose(file);
    printf("\nAll 3 records successfully written to 'class_records.txt'!\n\n");

    // --- STEP 2: REOPEN FILE AND READ ALL RECORDS BACK ---
    // Reopen the same file in read mode ("r") to read stored data from the beginning
    file = fopen("class_records.txt", "r");

    // Check again that the file opened properly for reading
    if (file == NULL) {
        printf("Error opening file for reading!\n");
        return 1;
    }

    printf("--- Reading Records from class_records.txt ---\n");
    char buffer[150];   // Temporary character array to hold each line read from the file

    // fgets() reads up to sizeof(buffer)-1 characters or until a newline; returns NULL at EOF
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);  // Display the line retrieved from the file onto the terminal
    }

    // Always close the file stream after reading to prevent resource leaks
    fclose(file);

    return 0;           // Return 0 to indicate successful program execution
}
