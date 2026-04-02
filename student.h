#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 学生信息结构体
typedef struct Student {
    char studentId[20];     // 学号
    char name[20];          // 姓名
    char gender[10];        // 性别
    char department[30];    // 院系
    char major[30];         // 专业
    char address[50];       // 通讯地址
    char phone[20];         // 电话
    char qq[20];            // QQ号
    char email[30];         // Email
} Student;

// 链表节点结构体
typedef struct Node {
    Student data;           // 学生信息
    struct Node* next;      // 指向下一个节点的指针
} Node;

// 函数声明

// 初始化链表
Node* initList();

// 添加学生信息
void addStudent(Node** head, Student student);

// 删除学生信息
int deleteStudent(Node** head, char* studentId);

// 修改学生信息
int updateStudent(Node* head, char* studentId, Student newStudent);

// 查找学生信息（按学号）
Student* findStudentById(Node* head, char* studentId);

// 模糊查询学生信息（按姓名）
void fuzzySearchByName(Node* head, char* name);

// 显示所有学生信息
void displayAllStudents(Node* head);

// 统计学生数量
int countStudents(Node* head);

// 按学号排序
void sortByStudentId(Node** head);

// 按姓名排序
void sortByName(Node** head);

// 从文件读取学生信息
void loadFromFile(Node** head, char* filename);

// 将学生信息保存到文件
void saveToFile(Node* head, char* filename);

// 清空链表
void clearList(Node** head);

// 显示学生详细信息
void displayStudentDetails(Student* student);

// 获取用户输入的学生信息
Student getStudentInput();

// 显示学生信息表格表头
void displayTableHeader();

// 清屏函数
void clearScreen();

// 日志功能相关函数
// 记录日志
void logMessage(const char* message);
// 获取当前时间字符串
char* getCurrentTime();

// CSV格式导入导出函数
// 导出学生信息到CSV文件
void exportToCSV(Node* head, const char* filename);
// 从CSV文件导入学生信息
void importFromCSV(Node** head, const char* filename);

// vCard格式导入导出函数
// 导出学生信息到vCard文件
void exportToVCF(Node* head, const char* filename);
// 从vCard文件导入学生信息
void importFromVCF(Node** head, const char* filename);

// 挂科学生信息结构体
typedef struct FailedStudent {
    char studentId[20];     // 学号
    char courseName[30];    // 科目名称
    struct FailedStudent* next;
} FailedStudent;

// 挂科学生信息处理函数
// 初始化挂科学生链表
FailedStudent* initFailedList();

// 加载挂科学生信息从文件
void loadFailedStudents(FailedStudent** head, const char* filename);

// 显示挂科学生信息
void displayFailedStudents(FailedStudent* head);

// 处理挂科学生信息（准备发送邮件）
void processFailedStudents(Node* studentList, FailedStudent* failedList);

// 清空挂科学生链表
void clearFailedList(FailedStudent** head);

#endif // STUDENT_H