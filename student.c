#include "student.h"
#include <time.h>

// Initialize the linked list
Node* initList() {
    return NULL;
}

// Create a new node
Node* createNode(Student student) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = student;
    newNode->next = NULL;
    return newNode;
}

// Add student information
void addStudent(Node** head, Student student) {
    Node* newNode = createNode(student);
    
    // If the list is empty, the new node becomes the head
    if (*head == NULL) {
        *head = newNode;
        printf("\nStudent information added successfully!\n");
        char logMsg[100];
        sprintf(logMsg, "Added student: ID=%s, Name=%s", student.studentId, student.name);
        logMessage(logMsg);
        return;
    }
    
    // Check if student ID already exists
    Node* temp = *head;
    while (temp != NULL) {
        if (strcmp(temp->data.studentId, student.studentId) == 0) {
            printf("\nError: Student ID %s already exists!\n", student.studentId);
            free(newNode);
            char logMsg[100];
            sprintf(logMsg, "Failed to add student (duplicate ID): ID=%s, Name=%s", student.studentId, student.name);
            logMessage(logMsg);
            return;
        }
        temp = temp->next;
    }
    
    // Add new node to the end of the list
    temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("\nStudent information added successfully!\n");
    char logMsg[100];
    sprintf(logMsg, "Added student: ID=%s, Name=%s", student.studentId, student.name);
    logMessage(logMsg);
}

// Delete student information
int deleteStudent(Node** head, char* studentId) {
    if (*head == NULL) {
        printf("\nList is empty, cannot delete!\n");
        char logMsg[100];
        sprintf(logMsg, "Failed to delete student (empty list): ID=%s", studentId);
        logMessage(logMsg);
        return 0;
    }
    
    Node* temp = *head;
    Node* prev = NULL;
    
    // Find the node to delete
    while (temp != NULL) {
        if (strcmp(temp->data.studentId, studentId) == 0) {
            // If it's the head node
            if (prev == NULL) {
                *head = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            printf("\nStudent information deleted successfully!\n");
            char logMsg[100];
            sprintf(logMsg, "Deleted student: ID=%s", studentId);
            logMessage(logMsg);
            return 1;
        }
        prev = temp;
        temp = temp->next;
    }
    
    printf("\nError: Student with ID %s not found!\n", studentId);
    char logMsg[100];
    sprintf(logMsg, "Failed to delete student (not found): ID=%s", studentId);
    logMessage(logMsg);
    return 0;
}

// Update student information
int updateStudent(Node* head, char* studentId, Student newStudent) {
    Node* temp = head;
    
    while (temp != NULL) {
        if (strcmp(temp->data.studentId, studentId) == 0) {
            temp->data = newStudent;
            printf("\nStudent information updated successfully!\n");
            char logMsg[100];
            sprintf(logMsg, "Updated student: ID=%s, Name=%s", studentId, newStudent.name);
            logMessage(logMsg);
            return 1;
        }
        temp = temp->next;
    }
    
    printf("\nError: Student with ID %s not found!\n", studentId);
    char logMsg[100];
    sprintf(logMsg, "Failed to update student (not found): ID=%s", studentId);
    logMessage(logMsg);
    return 0;
}

// Find student information by ID
Student* findStudentById(Node* head, char* studentId) {
    Node* temp = head;
    
    while (temp != NULL) {
        if (strcmp(temp->data.studentId, studentId) == 0) {
            return &(temp->data);
        }
        temp = temp->next;
    }
    
    return NULL;
}

// Fuzzy search student information by name
void fuzzySearchByName(Node* head, char* name) {
    Node* temp = head;
    int count = 0;
    
    printf("\nFuzzy Search Results: %s\n", name);
    displayTableHeader();
    
    while (temp != NULL) {
        if (strstr(temp->data.name, name) != NULL) {
            printf("%-15s%-10s%-8s%-20s%-20s%-30s%-15s%-15s%-25s\n",
                   temp->data.studentId,
                   temp->data.name,
                   temp->data.gender,
                   temp->data.department,
                   temp->data.major,
                   temp->data.address,
                   temp->data.phone,
                   temp->data.qq,
                   temp->data.email);
            count++;
        }
        temp = temp->next;
    }
    
    if (count == 0) {
        printf("\nNo students found with name containing '%s'!\n", name);
    } else {
        printf("\nTotal %d records found!\n", count);
    }
}

// Display student details
void displayStudentDetails(Student* student) {
    if (student == NULL) {
        printf("\nStudent information does not exist!\n");
        return;
    }
    
    printf("\nStudent Details:\n");
    printf("Student ID: %s\n", student->studentId);
    printf("Name: %s\n", student->name);
    printf("Gender: %s\n", student->gender);
    printf("Department: %s\n", student->department);
    printf("Major: %s\n", student->major);
    printf("Address: %s\n", student->address);
    printf("Phone: %s\n", student->phone);
    printf("QQ: %s\n", student->qq);
    printf("Email: %s\n", student->email);
}

// Display table header for student information
void displayTableHeader() {
    printf("%-15s%-10s%-8s%-20s%-20s%-30s%-15s%-15s%-25s\n",
           "ID", "Name", "Gender", "Department", "Major", "Address", "Phone", "QQ", "Email");
    printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
}

// Display all student information
void displayAllStudents(Node* head) {
    if (head == NULL) {
        printf("\nNo student information available!\n");
        return;
    }
    
    Node* temp = head;
    displayTableHeader();
    
    while (temp != NULL) {
        printf("%-15s%-10s%-8s%-20s%-20s%-30s%-15s%-15s%-25s\n",
               temp->data.studentId,
               temp->data.name,
               temp->data.gender,
               temp->data.department,
               temp->data.major,
               temp->data.address,
               temp->data.phone,
               temp->data.qq,
               temp->data.email);
        temp = temp->next;
    }
    
    printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("\nTotal %d student records displayed!\n", countStudents(head));
}

// Count the number of students
int countStudents(Node* head) {
    int count = 0;
    Node* temp = head;
    
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    
    return count;
}

// Swap data of two nodes
void swapNodesData(Node* node1, Node* node2) {
    Student temp = node1->data;
    node1->data = node2->data;
    node2->data = temp;
}

// Sort by student ID
void sortByStudentId(Node** head) {
    if (*head == NULL || (*head)->next == NULL) {
        return;
    }
    
    int swapped;
    Node* ptr1;
    Node* lptr = NULL;
    
    do {
        swapped = 0;
        ptr1 = *head;
        
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->data.studentId, ptr1->next->data.studentId) > 0) {
                swapNodesData(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
    
    printf("\nSorted by student ID successfully!\n");
}

// Sort by name
void sortByName(Node** head) {
    if (*head == NULL || (*head)->next == NULL) {
        return;
    }
    
    int swapped;
    Node* ptr1;
    Node* lptr = NULL;
    
    do {
        swapped = 0;
        ptr1 = *head;
        
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->data.name, ptr1->next->data.name) > 0) {
                swapNodesData(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
    
    printf("\nSorted by name successfully!\n");
}

// Load student information from file
void loadFromFile(Node** head, char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        // File doesn't exist, create a new file
        file = fopen(filename, "wb");
        if (file == NULL) {
            printf("\nError: Cannot create file %s!\n", filename);
            char logMsg[100];
            sprintf(logMsg, "Failed to create file: %s", filename);
            logMessage(logMsg);
            return;
        }
        fclose(file);
        char logMsg[100];
        sprintf(logMsg, "Created new data file: %s", filename);
        logMessage(logMsg);
        return;
    }
    
    // Clear the list
    clearList(head);
    
    Student student;
    while (fread(&student, sizeof(Student), 1, file) == 1) {
        addStudent(head, student);
    }
    
    fclose(file);
    printf("\nSuccessfully loaded student information from %s!\n", filename);
    printf("Total %d records loaded!\n", countStudents(*head));
    char logMsg[100];
    sprintf(logMsg, "Loaded data from file: %s", filename);
    logMessage(logMsg);
}

// Save student information to file
void saveToFile(Node* head, char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("\nError: Cannot open file %s!\n", filename);
        char logMsg[100];
        sprintf(logMsg, "Failed to open file for saving: %s", filename);
        logMessage(logMsg);
        return;
    }
    
    Node* temp = head;
    while (temp != NULL) {
        fwrite(&temp->data, sizeof(Student), 1, file);
        temp = temp->next;
    }
    
    fclose(file);
    printf("\nSuccessfully saved student information to %s!\n", filename);
    char logMsg[100];
    sprintf(logMsg, "Saved data to file: %s", filename);
    logMessage(logMsg);
}

// Clear the linked list
void clearList(Node** head) {
    Node* temp;
    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

// Get student information from user input
Student getStudentInput() {
    Student student;
    
    printf("\nPlease enter student information:\n");
    printf("Student ID: ");
    scanf("%s", student.studentId);
    printf("Name: ");
    scanf("%s", student.name);
    printf("Gender: ");
    scanf("%s", student.gender);
    printf("Department: ");
    scanf("%s", student.department);
    printf("Major: ");
    scanf("%s", student.major);
    printf("Address: ");
    scanf("%s", student.address);
    printf("Phone: ");
    scanf("%s", student.phone);
    printf("QQ: ");
    scanf("%s", student.qq);
    printf("Email: ");
    scanf("%s", student.email);
    
    return student;
}

// Clear screen function
void clearScreen() {
    // Simple clear screen implementation, output multiple newlines
    printf("\n\n\n\n\n\n\n\n\n\n");
    printf("\n\n\n\n\n\n\n\n\n\n");
}

// Get current time string
char* getCurrentTime() {
    static char timeStr[20];
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", t);
    return timeStr;
}

// Record log message to file
void logMessage(const char* message) {
    FILE* file = fopen("student_log.txt", "a");
    if (file == NULL) {
        printf("\nError: Cannot open log file!\n");
        return;
    }
    
    char* currentTime = getCurrentTime();
    fprintf(file, "[%s] %s\n", currentTime, message);
    
    fclose(file);
}

// Export student information to CSV file
void exportToCSV(Node* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("\nError: Cannot open file %s for writing!\n", filename);
        char logMsg[100];
        sprintf(logMsg, "Failed to open CSV file for export: %s", filename);
        logMessage(logMsg);
        return;
    }
    
    // Write CSV header
    fprintf(file, "Student ID,Name,Gender,Department,Major,Address,Phone,QQ,Email\n");
    
    // Write student data
    Node* temp = head;
    int count = 0;
    while (temp != NULL) {
        fprintf(file, "%s,%s,%s,%s,%s,%s,%s,%s,%s\n",
               temp->data.studentId,
               temp->data.name,
               temp->data.gender,
               temp->data.department,
               temp->data.major,
               temp->data.address,
               temp->data.phone,
               temp->data.qq,
               temp->data.email);
        temp = temp->next;
        count++;
    }
    
    fclose(file);
    printf("\nSuccessfully exported %d student records to %s!\n", count, filename);
    char logMsg[100];
    sprintf(logMsg, "Exported %d student records to CSV file: %s", count, filename);
    logMessage(logMsg);
}

// Import student information from CSV file
void importFromCSV(Node** head, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("\nError: Cannot open file %s for reading!\n", filename);
        char logMsg[100];
        sprintf(logMsg, "Failed to open CSV file for import: %s", filename);
        logMessage(logMsg);
        return;
    }
    
    // Skip CSV header
    char buffer[256];
    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        printf("\nError: Invalid CSV file format!\n");
        fclose(file);
        return;
    }
    
    // Import student data
    int count = 0;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        Student student;
        
        // Parse CSV line
        char* token = strtok(buffer, ",\n");
        if (token != NULL) strcpy(student.studentId, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.name, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.gender, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.department, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.major, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.address, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.phone, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.qq, token);
        token = strtok(NULL, ",\n");
        if (token != NULL) strcpy(student.email, token);
        
        // Add student to list
        addStudent(head, student);
        count++;
    }
    
    fclose(file);
    printf("\nSuccessfully imported %d student records from %s!\n", count, filename);
    char logMsg[100];
    sprintf(logMsg, "Imported %d student records from CSV file: %s", count, filename);
    logMessage(logMsg);
}

// Export student information to vCard file
void exportToVCF(Node* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("\nError: Cannot open file %s for writing!\n", filename);
        char logMsg[100];
        sprintf(logMsg, "Failed to open VCF file for export: %s", filename);
        logMessage(logMsg);
        return;
    }
    
    Node* temp = head;
    int count = 0;
    
    while (temp != NULL) {
        Student* student = &(temp->data);
        
        // Write vCard header
        fprintf(file, "BEGIN:VCARD\n");
        fprintf(file, "VERSION:3.0\n");
        
        // Write name
        fprintf(file, "FN:%s\n", student->name);
        
        // Split name into last name and first name
        char* space = strchr(student->name, ' ');
        if (space != NULL) {
            *space = '\0';
            fprintf(file, "N:%s;%s;;\n", student->name, space + 1);
            *space = ' ';
        } else {
            fprintf(file, "N:%s;;;\n", student->name);
        }
        
        // Write organization and department
        fprintf(file, "ORG:%s;%s\n", student->department, student->major);
        
        // Write contact information
        fprintf(file, "TEL;TYPE=CELL:%s\n", student->phone);
        fprintf(file, "EMAIL:%s\n", student->email);
        fprintf(file, "NOTE:Student ID:%s;Gender:%s;Address:%s;QQ:%s\n", 
               student->studentId, student->gender, student->address, student->qq);
        
        // Write vCard footer
        fprintf(file, "END:VCARD\n\n");
        
        temp = temp->next;
        count++;
    }
    
    fclose(file);
    printf("\nSuccessfully exported %d student records to %s!\n", count, filename);
    char logMsg[100];
    sprintf(logMsg, "Exported %d student records to VCF file: %s", count, filename);
    logMessage(logMsg);
}

// Import student information from vCard file
void importFromVCF(Node** head, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("\nError: Cannot open file %s for reading!\n", filename);
        char logMsg[100];
        sprintf(logMsg, "Failed to open VCF file for import: %s", filename);
        logMessage(logMsg);
        return;
    }
    
    char buffer[256];
    Student student;
    int inVCard = 0;
    int count = 0;
    
    // Initialize student struct
    memset(&student, 0, sizeof(Student));
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        // Remove trailing newline and whitespace
        char* end = buffer + strlen(buffer) - 1;
        while (end > buffer && isspace((unsigned char)*end)) {
            *end-- = '\0';
        }
        
        if (strncmp(buffer, "BEGIN:VCARD", 11) == 0) {
            inVCard = 1;
            memset(&student, 0, sizeof(Student));
        } else if (strncmp(buffer, "END:VCARD", 9) == 0) {
            inVCard = 0;
            addStudent(head, student);
            count++;
        } else if (inVCard) {
            // Parse vCard fields
            if (strncmp(buffer, "FN:", 3) == 0) {
                strcpy(student.name, buffer + 3);
            } else if (strncmp(buffer, "ORG:", 4) == 0) {
                char* org = buffer + 4;
                char* semicolon = strchr(org, ';');
                if (semicolon != NULL) {
                    *semicolon = '\0';
                    strcpy(student.department, org);
                    strcpy(student.major, semicolon + 1);
                } else {
                    strcpy(student.department, org);
                }
            } else if (strncmp(buffer, "TEL;TYPE=CELL:", 14) == 0 || strncmp(buffer, "TEL:", 4) == 0) {
                char* tel = strchr(buffer, ':') + 1;
                strcpy(student.phone, tel);
            } else if (strncmp(buffer, "EMAIL:", 6) == 0) {
                strcpy(student.email, buffer + 6);
            } else if (strncmp(buffer, "NOTE:", 5) == 0) {
                char* note = buffer + 5;
                char* token;
                
                // Parse NOTE field which contains studentId, gender, address, and QQ
                token = strstr(note, "Student ID:");
                if (token != NULL) {
                    token += 11;
                    char* end = strchr(token, ';');
                    if (end != NULL) *end = '\0';
                    strcpy(student.studentId, token);
                    if (end != NULL) token = end + 1;
                }
                
                token = strstr(note, "Gender:");
                if (token != NULL) {
                    token += 7;
                    char* end = strchr(token, ';');
                    if (end != NULL) *end = '\0';
                    strcpy(student.gender, token);
                    if (end != NULL) token = end + 1;
                }
                
                token = strstr(note, "Address:");
                if (token != NULL) {
                    token += 8;
                    char* end = strchr(token, ';');
                    if (end != NULL) *end = '\0';
                    strcpy(student.address, token);
                    if (end != NULL) token = end + 1;
                }
                
                token = strstr(note, "QQ:");
                if (token != NULL) {
                    strcpy(student.qq, token + 3);
                }
            }
        }
    }
    
    fclose(file);
    printf("\nSuccessfully imported %d student records from %s!\n", count, filename);
    char logMsg[100];
    sprintf(logMsg, "Imported %d student records from VCF file: %s", count, filename);
    logMessage(logMsg);
}

// 初始化挂科学生链表
FailedStudent* initFailedList() {
    return NULL;
}

// 从文件加载挂科学生信息
void loadFailedStudents(FailedStudent** head, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("\nError: Cannot open file %s for reading!\n", filename);
        char logMsg[100];
        sprintf(logMsg, "Failed to open failed students file for reading: %s", filename);
        logMessage(logMsg);
        return;
    }
    
    char buffer[256];
    int count = 0;
    
    // 跳过文件头（如果有）
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        // 检查是否有文件头
        if (strstr(buffer, "学号") != NULL || strstr(buffer, "Student ID") != NULL) {
            // 有文件头，继续读取下一行
        } else {
            // 没有文件头，将指针重新指向文件开头
            fseek(file, 0, SEEK_SET);
        }
    }
    
    // 读取挂科学生信息
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        // 解析每一行数据，假设格式为：学号,科目名称
        char* studentId = strtok(buffer, ",\n");
        char* courseName = strtok(NULL, ",\n");
        
        if (studentId != NULL && courseName != NULL) {
            // 创建新节点
            FailedStudent* newNode = (FailedStudent*)malloc(sizeof(FailedStudent));
            if (newNode == NULL) {
                printf("\nError: Memory allocation failed!\n");
                continue;
            }
            
            // 复制数据
            strcpy(newNode->studentId, studentId);
            strcpy(newNode->courseName, courseName);
            newNode->next = NULL;
            
            // 添加到链表末尾
            if (*head == NULL) {
                *head = newNode;
            } else {
                FailedStudent* temp = *head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newNode;
            }
            
            count++;
        }
    }
    
    fclose(file);
    printf("\nSuccessfully loaded %d failed student records from %s!\n", count, filename);
    char logMsg[100];
    sprintf(logMsg, "Loaded %d failed student records from file: %s", count, filename);
    logMessage(logMsg);
}

// 显示挂科学生信息
void displayFailedStudents(FailedStudent* head) {
    if (head == NULL) {
        printf("\nNo failed student records found!\n");
        return;
    }
    
    printf("\n===== 挂科学生信息 =====\n");
    printf("%-15s %-20s\n", "学号", "科目名称");
    printf("----------------------------------------\n");
    
    FailedStudent* temp = head;
    while (temp != NULL) {
        printf("%-15s %-20s\n", temp->studentId, temp->courseName);
        temp = temp->next;
    }
    printf("========================================\n");
}

// 处理挂科学生信息（准备发送邮件）
void processFailedStudents(Node* studentList, FailedStudent* failedList) {
    if (studentList == NULL) {
        printf("\nNo student records found!\n");
        return;
    }
    
    if (failedList == NULL) {
        printf("\nNo failed student records found!\n");
        return;
    }
    
    printf("\n===== 处理挂科学生信息 =====\n");
    printf("正在准备发送挂科通知邮件...\n");
    
    FailedStudent* failedTemp = failedList;
    int emailCount = 0;
    
    while (failedTemp != NULL) {
        // 查找对应的学生信息
        Student* student = findStudentById(studentList, failedTemp->studentId);
        
        if (student != NULL) {
            printf("\n找到学生信息：\n");
            printf("学号：%s\n", student->studentId);
            printf("姓名：%s\n", student->name);
            printf("科目：%s\n", failedTemp->courseName);
            printf("邮箱：%s\n", student->email);
            printf("- 准备发送挂科通知邮件\n");
            
            // 这里可以调用邮件发送函数
            // sendEmail(student->email, "挂科通知", emailContent);
            
            emailCount++;
        } else {
            printf("\n未找到学号为 %s 的学生信息！\n", failedTemp->studentId);
        }
        
        failedTemp = failedTemp->next;
    }
    
    printf("\n处理完成！共准备发送 %d 封挂科通知邮件。\n", emailCount);
    char logMsg[100];
    sprintf(logMsg, "Processed failed students: %d email notifications prepared", emailCount);
    logMessage(logMsg);
}

// 清空挂科学生链表
void clearFailedList(FailedStudent** head) {
    FailedStudent* temp;
    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    printf("\nFailed student list cleared!\n");
}