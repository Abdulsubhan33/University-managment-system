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
    char input[40];
    char *end;
    long value;

    while (1) {
        readText(message, input, sizeof(input));
        value = strtol(input, &end, 10);

        if (end != input && *end == '\0')
            return (int)value;

        printf("Invalid number. Try again.\n");
    }
}
float readFloat(char *message) {
    char input[40];
    char *end;
    float value;

    while (1) {
        readText(message, input, sizeof(input));
        value = strtof(input, &end);

        if (end != input && *end == '\0')
            return value;

        printf("Invalid number. Try again.\n");
    }
}
void pauseScreen() {
    char temp[8];
    printf("\nPress Enter to continue...");
    fgets(temp, sizeof(temp), stdin);
}

void line() {
    printf("------------------------------------------------------------\n");
}
int findStudent(char *id) {
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, id) == 0)
            return i;
    }
    return -1;
}

int findTeacher(char *id) {
    for (int i = 0; i < teacherCount; i++) {
        if (strcmp(teachers[i].id, id) == 0)
            return i;
    }
    return -1;
}

int findCourse(char *code) {
    for (int i = 0; i < courseCount; i++) {
        if (strcmp(courses[i].code, code) == 0)
            return i;
    }
    return -1;
}

int findMark(char *sid, char *code) {
    for (int i = 0; i < markCount; i++) {
        if (strcmp(marks[i].studentId, sid) == 0 &&
            strcmp(marks[i].courseCode, code) == 0)
            return i;
    }
    return -1;
}

int findAttendance(char *sid, char *code) {
    for (int i = 0; i < attendanceCount; i++) {
        if (strcmp(attendance[i].studentId, sid) == 0 &&
            strcmp(attendance[i].courseCode, code) == 0)
            return i;
    }
    return -1;
}

void saveStudents() {
    FILE *f = fopen("students.txt", "w");

    if (!f) return;

    for (int i = 0; i < studentCount; i++) {
        fprintf(f, "%s|%s|%s|%s|%d|%d\n",
                students[i].id,
                students[i].password,
                students[i].name,
                students[i].program,
                students[i].semester,
                students[i].active);
    }

    fclose(f);
}

void saveTeachers() {
    FILE *f = fopen("teachers.txt", "w");

    if (!f) return;

    for (int i = 0; i < teacherCount; i++) {
        fprintf(f, "%s|%s|%s|%s\n",
                teachers[i].id,
                teachers[i].password,
                teachers[i].name,
                teachers[i].department);
    }

    fclose(f);
}

void saveCourses() {
    FILE *f = fopen("courses.txt", "w");

    if (!f) return;

    for (int i = 0; i < courseCount; i++) {
        fprintf(f, "%s|%s|%d|%s\n",
                courses[i].code,
                courses[i].title,
                courses[i].credits,
				courses[i].teacherId);
    }
    fclose(f);
}
void saveMarks() {
    FILE *f = fopen("marks.txt", "w");

    if (!f) return;

    for (int i = 0; i < markCount; i++) {
        fprintf(f, "%s|%s|%.1f\n",
                marks[i].studentId,
                marks[i].courseCode,
                marks[i].marks);
    }

    fclose(f);
}

void saveAttendance() {
    FILE *f = fopen("attendance.txt", "w");

    if (!f) return;

    for (int i = 0; i < attendanceCount; i++) {
        fprintf(f,"%s|%s|%d|%d\n",
                attendance[i].studentId,
                attendance[i].courseCode,
                attendance[i].total,
                attendance[i].attended);
    }

    fclose(f);
}

void addStudent() {
    Student s = {0};

    if (studentCount >= MAX_STUDENTS) {
        printf("Student storage is full.\n");
        return;
    }
    
    readText("Student ID: ", s.id, sizeof(s.id));
     s.id[sizeof(s.id) - 1] = '\0';

if (s.id[0] == '\0') {
    printf("Student ID cannot be empty.\n");
    return;
}

