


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