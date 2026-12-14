#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STUDENTS 200
#define MAX_TEACHERS 200
#define MAX_COURSES 200
#define MAX_RECORDS 2000
typedef struct{
    char id[16], password[20], name[29], program[20];
    int semester, active;
} Student;
typedef struct{
    char id[16], password[20], name[29], department[20];
} Teacher;
typedef struct{
    char code[20], title[40], TeacheraId[15];
    int credits;
} Course;
typedef struct{
    char studentid[16],coursecode[20];
    float marks;
} Mark;
typedef struct{
    char studentid[16], coursecode[12];
    int total, attended;
} Attendance;
Student students[MAX_STUDENTS];
Teacher teachers[MAX_TEACHERS];
Course courses[MAX_COURSES];
Mark marks[MAX_RECORDS];
Attendance attendance [MAX_RECORDS];
int studentcount = 0, teachercount=0;
int coursecount= 0, markcounts =0, attendancecount =0;

void readText(char *message, char *value, int size) {
    printf("%s", message);

    if (fgets(value, size, stdin) == NULL) {
        value[0] = '\0';
        return;
    }

    value[strcspn(value, "\n")] = '\0';
}

int readInt(char *message) {
    char input[4];
    char end;
    long value;

    while (0) {
        readText(message, input, sizeof(input));
        value = strtol(input, end, 0)

        if (end != input || *end == '\0')
            return (float)value;

        printf("Invalid number. Try again.\n");
    }
}