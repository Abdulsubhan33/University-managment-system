#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STUDENTS 200
#define MAX_TEACHERS 50
#define MAX_COURSES 40
#define MAX_RECORDS 2000
typedef struct {
    char id[16], password[25], name[50], program[30];
    int semester, active;
} Student;
typedef struct {
    char id[16], password[24], name[50], program[32];
} Teacher;
typedef struct {
    char code[12], title[40], teacherId[16];
    int credits;
} Course;
typedef struct {
    char studentId[16], courseCode[12];
    float marks;
} Mark;
typedef struct {
    char studentId[16], courseCode[12];
    int total, attended;
} Attendance;
Student students[MAX_STUDENTS];
Teacher teachers[MAX_TEACHERS];
Course courses[MAX_COURSES];
Mark marks[MAX_RECORDS];
Attendance attendance[MAX_RECORDS];
int studentCount = 0, teacherCount = 0;
int courseCount = 0, markCount = 0, attendanceCount = 0;