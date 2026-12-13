int ownsCourse(char *teacherId, char *code) {
    int ci = findCourse(code);

    return ci >= 0 &&
        strcmp(courses[ci].teacherId, teacherId) == 0;
}

void teacherCourses(char *id) {
    int found = 0;

    line();

    for (int i = 0; i < courseCount; i++) {
        if (strcmp(courses[i].teacherId, id) == 0) {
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
        if (markCount >= MAX_RECORDS) {
            printf("Marks storage full.\n");
            return;
        }

        strcpy(marks[markCount].studentId, sid);
        strcpy(marks[markCount].courseCode, code);
        marks[markCount].marks = value;

        markCount++;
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
        if (attendanceCount >= MAX_RECORDS) {
            printf("Attendance storage full.\n");
            return;
        }

        strcpy(attendance[attendanceCount].studentId, sid);
        strcpy(attendance[attendanceCount].courseCode, code);

        attendance[attendanceCount].total = 1;
        attendance[attendanceCount].attended = present;

        attendanceCount++;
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

    for (int i = 0; i < markCount; i++) {
        if (strcmp(marks[i].studentId, sid) == 0) {
            int ci = findCourse(marks[i].courseCode);

            if (ci >= 0 &&
                strcmp(courses[ci].teacherId, teacherId) == 0) {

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

/* ================= LOGIN SYSTEM ================= */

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