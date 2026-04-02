#include "student.h"

// Display main menu
void displayMainMenu() {
    clearScreen();
    printf("===========================================\n");
    printf("       Student Contact Management System\n");
    printf("===========================================\n");
    printf("1. Add Student Information\n");
    printf("2. Delete Student Information\n");
    printf("3. Update Student Information\n");
    printf("4. Query Student Information\n");
    printf("5. Display All Students\n");
    printf("6. Count Students\n");
    printf("7. Sort Students\n");
    printf("8. Export/Import Functions\n");
    printf("0. Exit System\n");
    printf("===========================================\n");
    printf("Please select a function (0-8): ");
}

// Display query submenu
void displayQueryMenu() {
    clearScreen();
    printf("===========================================\n");
    printf("       Query Student Information\n");
    printf("===========================================\n");
    printf("1. Exact Query by Student ID\n");
    printf("2. Fuzzy Query by Name\n");
    printf("0. Return to Main Menu\n");
    printf("===========================================\n");
    printf("Please select query method (0-2): ");
}

// Display sort submenu
void displaySortMenu() {
    clearScreen();
    printf("===========================================\n");
    printf("       Sort Student Information\n");
    printf("===========================================\n");
    printf("1. Sort by Student ID\n");
    printf("2. Sort by Name\n");
    printf("0. Return to Main Menu\n");
    printf("===========================================\n");
    printf("Please select sort method (0-2): ");
}

// Display export/import submenu
void displayExportImportMenu() {
    clearScreen();
    printf("===========================================\n");
    printf("       Export/Import Functions\n");
    printf("===========================================\n");
    printf("1. Save Current Data to File\n");
    printf("2. Load Data from File\n");
    printf("3. Export to CSV File\n");
    printf("4. Import from CSV File\n");
    printf("5. Export to vCard File\n");
    printf("6. Import from vCard File\n");
    printf("0. Return to Main Menu\n");
    printf("===========================================\n");
    printf("Please select operation (0-6): ");
}

// Handle add student function
void handleAddStudent(Node** head) {
    clearScreen();
    Student student = getStudentInput();
    addStudent(head, student);
}

// Handle delete student function
void handleDeleteStudent(Node** head) {
    clearScreen();
    char studentId[20];
    printf("\nPlease enter the student ID to delete: ");
    scanf("%s", studentId);
    
    // Find student information first
    Student* student = findStudentById(*head, studentId);
    if (student != NULL) {
        printf("\nAre you sure you want to delete the following student information?\n");
        displayStudentDetails(student);
        printf("\nEnter 'Y' to confirm deletion, other keys to cancel: ");
        char confirm;
        scanf(" %c", &confirm);
        
        if (confirm == 'Y' || confirm == 'y') {
            deleteStudent(head, studentId);
        } else {
            printf("\nDeletion canceled!\n");
        }
    }
}

// Handle update student function
void handleUpdateStudent(Node* head) {
    clearScreen();
    char studentId[20];
    printf("\nPlease enter the student ID to update: ");
    scanf("%s", studentId);
    
    // Find student information first
    Student* student = findStudentById(head, studentId);
    if (student != NULL) {
        printf("\nCurrent student information: \n");
        displayStudentDetails(student);
        printf("\nPlease enter new student information: \n");
        
        Student newStudent = getStudentInput();
        strcpy(newStudent.studentId, studentId); // Keep the same student ID
        
        printf("\nAre you sure you want to update the student information?\n");
        printf("Enter 'Y' to confirm update, other keys to cancel: ");
        char confirm;
        scanf(" %c", &confirm);
        
        if (confirm == 'Y' || confirm == 'y') {
            updateStudent(head, studentId, newStudent);
        } else {
            printf("\nUpdate canceled!\n");
        }
    } else {
        printf("\nStudent with ID %s not found!\n", studentId);
    }
}

// Handle query student function
void handleQueryStudent(Node* head) {
    int choice;
    while (1) {
        displayQueryMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                clearScreen();
                char studentId[20];
                printf("\nPlease enter the student ID to query: ");
                scanf("%s", studentId);
                
                Student* student = findStudentById(head, studentId);
                displayStudentDetails(student);
                break;
            }
            case 2: {
                clearScreen();
                char name[20];
                printf("\nPlease enter the student name to query (fuzzy search): ");
                scanf("%s", name);
                fuzzySearchByName(head, name);
                break;
            }
            case 0:
                return;
            default:
                printf("\nInvalid input, please try again!\n");
        }
        
        printf("\nPress any key to return to query menu...");
        getchar(); // Clear input buffer
        getchar(); // Wait for user to press a key
    }
}

// Handle display all students function
void handleDisplayAllStudents(Node* head) {
    clearScreen();
    if (head == NULL) {
        printf("\nThe contact list is empty!\n");
    } else {
        printf("\nAll student information: \n");
        displayAllStudents(head);
    }
}

// Handle count students function
void handleCountStudents(Node* head) {
    clearScreen();
    int count = countStudents(head);
    printf("\nTotal number of students in the contact list: %d\n", count);
}

// Handle sort students function
void handleSortStudents(Node** head) {
    int choice;
    while (1) {
        displaySortMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                clearScreen();
                sortByStudentId(head);
                displayAllStudents(*head);
                break;
            case 2:
                clearScreen();
                sortByName(head);
                displayAllStudents(*head);
                break;
            case 0:
                return;
            default:
                printf("\nInvalid input, please try again!\n");
        }
        
        printf("\nPress any key to return to sort menu...");
        getchar(); // Clear input buffer
        getchar(); // Wait for user to press a key
    }
}

// Handle export/import functions
void handleExportImport(Node** head) {
    int choice;
    char filename[50] = "studentdata.dat";
    char csvFilename[50] = "students.csv";
    char vcfFilename[50] = "students.vcf";
    
    while (1) {
        displayExportImportMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                clearScreen();
                saveToFile(*head, filename);
                break;
            case 2:
                clearScreen();
                loadFromFile(head, filename);
                break;
            case 3:
                clearScreen();
                printf("\nExporting to CSV file...\n");
                exportToCSV(*head, csvFilename);
                break;
            case 4:
                clearScreen();
                printf("\nImporting from CSV file...\n");
                importFromCSV(head, csvFilename);
                break;
            case 5:
                clearScreen();
                printf("\nExporting to vCard file...\n");
                exportToVCF(*head, vcfFilename);
                break;
            case 6:
                clearScreen();
                printf("\nImporting from vCard file...\n");
                importFromVCF(head, vcfFilename);
                break;
            case 0:
                return;
            default:
                printf("\nInvalid input, please try again!\n");
        }
        
        printf("\nPress any key to return to export/import menu...");
        getchar(); // Clear input buffer
        getchar(); // Wait for user to press a key
    }
}

int main() {
    Node* head = initList();
    char filename[50] = "studentdata.dat";
    int choice;
    
    // Load data from file when program starts
    loadFromFile(&head, filename);
    
    while (1) {
        displayMainMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                handleAddStudent(&head);
                break;
            case 2:
                handleDeleteStudent(&head);
                break;
            case 3:
                handleUpdateStudent(head);
                break;
            case 4:
                handleQueryStudent(head);
                break;
            case 5:
                handleDisplayAllStudents(head);
                break;
            case 6:
                handleCountStudents(head);
                break;
            case 7:
                handleSortStudents(&head);
                break;
            case 8:
                handleExportImport(&head);
                break;
            case 0:
                clearScreen();
                // Save data before exiting
                saveToFile(head, filename);
                printf("\nThank you for using the Student Contact Management System!\n");
                printf("All data has been saved. Goodbye!\n");
                clearList(&head);
                return 0;
            default:
                printf("\nInvalid input, please try again!\n");
        }
        
        // If not exiting, wait for user to press a key to return to main menu
        if (choice != 0) {
            printf("\nPress any key to return to main menu...");
            getchar(); // Clear input buffer
            getchar(); // Wait for user to press a key
        }
    }
}