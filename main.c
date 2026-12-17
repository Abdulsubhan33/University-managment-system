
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
    char code[20], title[40], teacherid[15];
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
    for (int i = 0; i < studentcount; i++) {
        if (strcmp(students[i].id, id) == 0)
            return i;
    }
    return -1;
}

int findTeacher(char *id) {
    for (int i = 0; i < teachercount; i++) {
        if (strcmp(teachers[i].id, id) == 0)
            return i;
    }
    return -1;
}

int findCourse(char *code) {
    for (int i = 0; i < coursecount; i++) {
        if (strcmp(courses[i].code, code) == 0)
            return i;
    }
    return -1;
}

int findMark(char *sid, char *code) {
    for (int i = 0; i < markcounts; i++) {
        if (strcmp(marks[i].studentid, sid) == 0 &&
            strcmp(marks[i].coursecode, code) == 0)
            return i;
    }
    return -1;
}

int findAttendance(char *sid, char *code) {
    for (int i = 0; i < attendancecount; i++) {
        if (strcmp(attendance[i].studentid, sid) == 0 &&
            strcmp(attendance[i].coursecode, code) == 0)
            return i;
    }
    return -1;
}

void saveStudents() {
    FILE *f = fopen("students.txt", "w");

    if (!f) return;

    for (int i = 0; i < studentcount; i++) {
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

    for (int i = 0; i < teachercount; i++) {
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

    for (int i = 0; i < coursecount; i++) {
        fprintf(f, "%s|%s|%d|%s\n",
                courses[i].code,
                courses[i].title,
                courses[i].credits,
				courses[i].teacherid);
    }
    fclose(f);
}
void saveMarks() {
    FILE *f = fopen("marks.txt", "w");

    if (!f) return;

    for (int i = 0; i < markcounts; i++) {
        fprintf(f, "%s|%s|%.1f\n",
                marks[i].studentid,
                marks[i].coursecode,
                marks[i].marks);
    }

    fclose(f);
}

void saveAttendance() {
    FILE *f = fopen("attendance.txt", "w");

    if (!f) return;

    for (int i = 0; i < attendancecount; i++) {
        fprintf(f,"%s|%s|%d|%d\n",
                attendance[i].studentid,
                attendance[i].coursecode,
                attendance[i].total,
                attendance[i].attended);
    }

    fclose(f);
}

void addStudent() {
    Student s = {0};
    if (studentcount >= MAX_STUDENTS) {
        printf("Student storage is full.\n");
        return;
    }    
    readText("Student ID: ", s.id, sizeof(s.id));
     s.id[sizeof(s.id) - 1] = '\0';

if (s.id[0] == '\0') {
    printf("Student ID cannot be empty.\n");
    return;
}

if (findStudent(s.id) != -1) {
    printf("Student already exists.\n");
    return;
}
readText("Password: ", s.password, sizeof(s.password));
    readText("Full Name: ", s.name, sizeof(s.name));
    readText("Program: ", s.program, sizeof(s.program));

    s.semester = readInt("Semester: ");

    if (s.semester < 1 || s.semester > 12) {
        printf("Invalid semester.\n");
        return;
    }

    s.active = 1;

    students[studentcount++] = s;
    saveStudents();

    printf("Student added successfully!\n");
    
}
    void viewStudents() {
    line();
    printf("%-12s %-22s %-12s %-8s %-10s\n",
        "ID", "NAME", "PROGRAM", "SEMESTER", "STATUS");
    line();

    for (int i = 0; i < studentcount; i++) {
        printf("%-12s %-22.22s %-12s %-8d %-10s\n",
            students[i].id,
            students[i].name,
            students[i].program,
            students[i].semester,
            students[i].active ? "Active" : "Inactive");
    }
    if (studentcount == 0)
        printf("No students found.\n");
    line();
}

void addTeacher() {
    Teacher t;

    if (teachercount >= MAX_TEACHERS) {
        printf("Teacher storage is full.\n");
        return;
    }
    readText("Teacher ID: ", t.id, sizeof(t.id));
    if (findTeacher(t.id) != -1) {
        printf("Teacher already exists.\n");
        return;
    }
    readText("Password: ", t.password, sizeof(t.password));
    readText("Teacher Name: ", t.name, sizeof(t.name));
    readText("Department: ", t.department, sizeof(t.department));
    teachers[teachercount++] = t;
    saveTeachers();
    printf("Teacher added successfully!\n");
}
void viewTeachers() {
    line();
    for (int i = 0; i < teachercount; i++) {
        printf("%s | %s | %s\n",
            teachers[i].id,
            teachers[i].name,
            teachers[i].department);
    }
    if (teachercount == 0)
        printf("No teachers found.\n");
    line();
}
void addCourse() {
    Course c;
    if (coursecount >= MAX_COURSES) {
        printf("Course storage is full.\n");
        return;
    }
    readText("Course Code: ", c.code, sizeof(c.code));
    if (findCourse(c.code) != -1) {
        printf("Course already exists.\n");
        return;
    }
    readText("Course Title: ", c.title, sizeof(c.title));
    c.credits = readInt("Credit Hours: ");
    if (c.credits < 1 || c.credits > 6) {
        printf("Invalid credit hours.\n");
        return;
    }
    readText("Teacher ID: ", c.teacherid, sizeof(c.teacherid));

    if (findTeacher(c.teacherid) == -1) {
        printf("Teacher not found.\n");
        return;
    }
    courses[coursecount++] = c;
    saveCourses();
    printf("Course added successfully!\n");
}
void viewCourses() {
    line();
    for (int i = 0; i < coursecount; i++) {
        int ti = findTeacher(courses[i].teacherid);
        printf("%s | %s | Credits: %d | Teacher: %s\n",
            courses[i].code,
            courses[i].title,
            courses[i].credits,
            ti >= 0 ? teachers[ti].name : "Unknown");
    }
    if (coursecount == 0)
        printf("No courses found.\n");
    line();
}
void adminMenu() {
    int choice;
    do {
        printf("\n========== ADMIN DASHBOARD ==========\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Add Teacher\n");
        printf("4. View Teachers\n");
        printf("5. Add Course\n");
        printf("6. View Courses\n");
        printf("0. Logout\n");

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: addTeacher(); break;
            case 4: viewTeachers(); break;
            case 5: addCourse(); break;
            case 6: viewCourses(); break;
            case 0: printf("Logging out...\n"); break;
            default: printf("Invalid choice.\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}
float gradePoint(float m) {
    if (m >= 85) return 4.0;
    if (m >= 80) return 3.7;
    if (m >= 75) return 3.3;
    if (m >= 70) return 3.0;
    if (m >= 65) return 2.7;
    if (m >= 60) return 2.3;
    if (m >= 55) return 2.0;
    if (m >= 50) return 1.7;
    if (m >= 45) return 1.3;
    return 0.0;
}

char letterGrade(float m) {
    if (m >= 85) return 'A';
    if (m >= 75) return 'B';
    if (m >= 65) return 'C';
    if (m >= 50) return 'D';
    return 'F';
}

void viewResults(char *id) {
    float totalPoints = 0;
    int totalCredits = 0;

    line();
    printf("RESULT CARD: %s\n", id);
    line();

    printf("%-10s %-30s %-8s %-8s\n",
        "CODE", "COURSE", "MARKS", "GRADE");

    line();

    for (int i = 0; i < markcounts; i++) {
        if (strcmp(marks[i].studentid, id) == 0) {
            int ci = findCourse(marks[i].coursecode);

            if (ci >= 0) {
                printf("%-10s %-30s %-8.1f %-8c\n",
                    courses[ci].code,
                    courses[ci].title,
                    marks[i].marks,
                    letterGrade(marks[i].marks));

                totalPoints += gradePoint(marks[i].marks) *
                               courses[ci].credits;

                totalCredits += courses[ci].credits;
            }
        }
    }

    

        if (totalCredits > 0) {
        line();
        printf("Total Credits: %d\n", totalCredits);
        printf("GPA: %.2f / 4.00\n",
            totalPoints / totalCredits);
    } else {
        printf("No results available.\n");
    }

    line();
}

void viewAttendance(char *id) {
    line();

    printf("%-12s %-12s %-12s %-12s\n",
        "COURSE", "ATTENDED", "TOTAL", "PERCENTAGE");

    line();

    for (int i = 0; i < attendancecount; i++) {
        if (strcmp(attendance[i].studentid, id) == 0) {
            float percentage = 0;

            if (attendance[i].total > 0) {
                percentage =
                    (float)attendance[i].attended /
                    attendance[i].total * 100;
            }

            printf("%-12s %-12d %-12d %.1f%%\n",
                attendance[i].coursecode,
                attendance[i].attended,
                attendance[i].total,
                percentage);
        }
    }
    line();
}
void studentMenu(char *id) {
    int choice;
    do {
        int si = findStudent(id);
        
        printf("\n========== STUDENT DASHBOARD ==========\n");

        if (si >= 0)
            printf("Welcome, %s\n", students[si].name);

        printf("1. View Result Card\n");
        printf("2. View Attendance\n");
        printf("0. Logout\n");

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: viewResults(id); break;
            case 2: viewAttendance(id); break;
            case 0: printf("Logging out...\n"); break;
            default: printf("Invalid choice.\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}
int ownsCourse(char *teacherId, char *code) {
    int ci = findCourse(code);

    return ci >= 0 &&
        strcmp(courses[ci].teacherid, teacherId) == 0;
}
void teacherCourses(char *id) {
    int found = 0;
    line();
    for (int i = 0; i < coursecount; i++) {
        if (strcmp(courses[i].teacherid, id) == 0) {
            printf("%s | %s | Credits: %d\n",
                courses[i].code,
                courses[i].title,
                courses[i].credits);
            found = 1;
        }
    }

    if (!found)
        printf("No courses assigned.\n");

    line();
}

void enterMarks(char *teacherId) {
    char code[12], sid[16];
    float value;

    readText("Course Code: ", code, sizeof(code));

    if (!ownsCourse(teacherId, code)) {
        printf("This course is not assigned to you.\n");
        return;
    }

    readText("Student ID: ", sid, sizeof(sid));

    if (findStudent(sid) < 0) {
        printf("Student not found.\n");
        return;
    }

    value = readFloat("Enter Marks (0-100): ");

    if (value < 0 || value > 100) {
        printf("Marks must be between 0 and 100.\n");
        return;
    }

    int mi = findMark(sid, code);

    if (mi >= 0) {
        marks[mi].marks = value;
    } else {
        if (markcounts >= MAX_RECORDS) {
            printf("Marks storage full.\n");
            return;
        }
        strcpy(marks[markcounts].studentid, sid);
        strcpy(marks[markcounts].coursecode, code);
        marks[markcounts].marks = value;
        markcounts++;
    }
    saveMarks();
    printf("Marks saved successfully!\n");
}
   void markAttendance(char *teacherId) {
    char code[12], sid[16];
    int present;
    readText("Course Code: ", code, sizeof(code));

    if (!ownsCourse(teacherId, code)) {
        printf("This course is not assigned to you.\n");
        return;
    }

    readText("Student ID: ", sid, sizeof(sid));

    if (findStudent(sid) < 0) {
        printf("Student not found.\n");
        return;
    }

    present = readInt("Present? (1=Yes, 0=No): ");

    if (present != 0 && present != 1) {
        printf("Invalid choice.\n");
        return;
    }

    int ai = findAttendance(sid, code);

    if (ai >= 0) {
        attendance[ai].total++;

        if (present == 1)
            attendance[ai].attended++;
    } else {
        if (attendancecount >= MAX_RECORDS) {
            printf("Attendance storage full.\n");
            return;
        }
        strcpy(attendance[attendancecount].studentid, sid);
        strcpy(attendance[attendancecount].coursecode, code);

        attendance[attendancecount].total = 1;
        attendance[attendancecount].attended = present;
        attendancecount++;
    }
    saveAttendance();
    printf("Attendance marked successfully!\n");
}

void teacherViewStudent(char *teacherId) {
    char sid[16];
    int found = 0;

    readText("Student ID: ", sid, sizeof(sid));

    int si = findStudent(sid);

    if (si < 0) {
        printf("Student not found.\n");
        return;
    }
    line();
    printf("Student: %s\n", students[si].name);
    line();
    for (int i = 0; i < markcounts; i++) {
        if (strcmp(marks[i].studentid, sid) == 0) {
            int ci = findCourse(marks[i].coursecode);
            if (ci >= 0 &&
                strcmp(courses[ci].teacherid, teacherId) == 0) {
                printf("%s | %s | %.1f | Grade %c\n",
                    courses[ci].code,
                    courses[ci].title,
                    marks[i].marks,
                    letterGrade(marks[i].marks));

                found = 1;
            }
        }
    }
    if (!found)
        printf("No results in your courses.\n");
    line();
}
void teacherMenu(char *id) {
    int choice;
    do {
        printf("\n========== TEACHER DASHBOARD ==========\n");
        printf("1. View My Courses\n");
        printf("2. Enter Student Marks\n");
        printf("3. Mark Attendance\n");
        printf("4. View Student Results\n");
        printf("0. Logout\n");

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: teacherCourses(id); break;
            case 2: enterMarks(id); break;
            case 3: markAttendance(id); break;
            case 4: teacherViewStudent(id); break;
            case 0: printf("Logging out...\n"); break;
            default: printf("Invalid choice.\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}

void login() {
    int role, index;
    char id[16], password[24];

    printf("\n========== LOGIN PORTAL ==========\n");
    printf("1. Admin Login\n");
    printf("2. Student Login\n");
    printf("3. Teacher Login\n");
    printf("0. Back\n");

    role = readInt("Select Role: ");

    if (role == 0)
        return;

    if (role < 1 || role > 3) {
        printf("Invalid role.\n");
        return;
    }

    readText("Enter ID: ", id, sizeof(id));
    readText("Enter Password: ", password, sizeof(password));

    if (role == 1) {
        if (strcmp(id, "admin") == 0 &&
            strcmp(password, "admin123") == 0) {

            printf("\nAdmin login successful!\n");
            adminMenu();

        } else {
            printf("\nInvalid admin credentials.\n");
        }
    }

    else if (role == 2) {
        index = findStudent(id);

        if (index >= 0 &&
            students[index].active &&
            strcmp(students[index].password, password) == 0) {

            printf("\nStudent login successful!\n");
            studentMenu(id);

        } else {
            printf("\nInvalid student credentials.\n");
        }
    }

    else if (role == 3) {
        index = findTeacher(id);

        if (index >= 0 &&
            strcmp(teachers[index].password, password) == 0) {

            printf("\nTeacher login successful!\n");
            teacherMenu(id);

        } else {
            printf("\nInvalid teacher credentials.\n");
        }
    }
}
void seedData(){
    FILE *f;
    f = fopen("students.txt", "r");
    if(!f){
        f = fopen("students.txt", "w");
       if (f) {
            fprintf(f, "STU001|1234|Ali Khan|BSCS|1|1\n");
            fprintf(f, "STU002|1234|Sara Ahmed|BSCS|1|1\n");
            fclose(f);
        }
    } else fclose(f);
    f = fopen("teachers.txt", "r");
    if (!f) {
        f = fopen("teachers.txt", "w");
        if (f) {
            fprintf(f, "TCH001|1234|Dr. Imran|Computer Science\n");
            fclose(f);
        }
    } else fclose(f);
    f = fopen("courses.txt", "r");
    if (!f) {
        f = fopen("courses.txt", "w");
        if (f) {
            fprintf(f, "CS101|Programming Fundamental|3|TCH001\n");
            fprintf(f, "MA101|Marketing Analytics|3|TCH001\n");
            fclose(f);
        }
    } else fclose(f);
    f = fopen("marks.txt", "r");
    if (!f) {
        f = fopen("marks.txt", "w");
        if (f) {
            fprintf(f, "STU001|CS101|78.5\n");
            fprintf(f, "STU001|MA101|65.0\n");
            fclose(f);
        }
    } else fclose(f);
    f = fopen("attendance.txt", "r");
    if(!f){
        f = fopen("attendance.txt", "w");
        if (f){
            fprintf(f, "STU001|CS101|20|18\n");
            fprintf(f, "STU001|MA101|15|11\n");
            fclose(f);
        }
    }else fclose(f);
}
void loadData(){
    FILE *f;
    char row[3000];
    f = fopen("students.txt","r");
    if (f){
        while(fgets(row, sizeof(row),f)&& studentcount < MAX_STUDENTS){
            Student s;
            if (sscanf(row, "%15[^|]|%19[^|]|%28[^|]|%19[^|]|%d|%d", s.id, s.password, s.name, s.program, &s.semester, &s.active) == 6)
            {
                students[studentcount++]=s;
            }
        }
        fclose(f);
    }
    f = fopen("teachers.txt", "r");
    if (f){
        while (fgets(row, sizeof(row),f)&& teachercount < MAX_TEACHERS){
            Teacher t;
            if (sscanf(row, "%15[^|]|%19[^|]|%28[^|]|%19[^\n]", t.id, t.password, t.name, t.department) == 4){
                teachers[teachercount++] =t;
            }
        }
        fclose(f);
    }
    f = fopen("courses.txt", "r");
    if (f) {
        while (fgets(row, sizeof(row), f) &&
               coursecount< MAX_COURSES) {
            Course c;

            if (sscanf(row, "%19[^|]|%39[^|]|%d|%14[^\n]",
                c.code, c.title, &c.credits, c.teacherid) == 4)  {
                courses[coursecount++] = c;
            }
        }
        fclose(f);
    }
   f = fopen("marks.txt", "r");
    if (f) {
        while (fgets(row, sizeof(row), f) &&
               markcounts < MAX_RECORDS) {
            Mark m;

            if (sscanf(row, "%15[^|]|%11[^|]|%f",
                m.studentid, m.coursecode, &m.marks) == 3) {
                marks[markcounts++] = m;
            }
        }
        fclose(f);
    }
    f = fopen("attendance.txt", "r");
    if (f) {
        while (fgets(row, sizeof(row), f) &&
               attendancecount < MAX_RECORDS) {
            Attendance a;

            if (sscanf(row, "%15[^|]|%11[^|]|%d|%d",
                a.studentid, a.coursecode,
                &a.total, &a.attended) == 4) {
                attendance[attendancecount++] = a;
            }
        }
        fclose(f);
    }
}
    int main(){
        int choice;
        seedData();
        loadData();
        while(1){
            printf("\n");
            line();
            printf("---- University Management System ----- \n");
            line();
            printf("1. LogIn\n");
            printf("2. Exit\n");
            choice = readInt("Enter Choice: ");
            if (choice == 1){
                login();
            }else if (choice == 2){
                printf("Thank you for using our system.");
                break;
            }
            else{
                printf("Invalid Input.\n");
            }
        }
        return 0;
    }


