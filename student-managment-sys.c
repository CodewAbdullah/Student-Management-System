#include <stdio.h>
#include <string.h>

int addstudent();
int searchstudent();
void showall();
void sortsys();
void deletestudent();
void saveinfo();
void loadinfo();

typedef struct {
    char name[50];
    int id;
    char division[50];
    float gpa;
} students;

students s[100];
int scount = 0;


int main() {

    loadinfo();
    int exitflag = 0;

    do {

        int choice = 0;

        printf("==== Student Managment system ====\n");
        printf("      ==== By Abdullah ====\n");

        printf("\n1. Add Student.\n");
        printf("2. Search student.\n");
        printf("3. Show All Students.\n");
        printf("4. Filter by GPA.\n");
        printf("5. Delete Student Info.\n");
        printf("6. Save & Exit\n");

        printf("\nChoose an option: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
            addstudent();
            break;
            case 2:
            searchstudent();
            break;
            case 3:
            showall();
            break;
            case 4:
            sortsys();
            break;
            case 5:
            deletestudent();
            break;
            case 6:
            printf("Are you sure ?(1.Yes / 2.No): ");
            scanf("%d", &exitflag);
            saveinfo();
            break;
        }

    } while (exitflag != 1);

    return 0;
}

int addstudent() {
    int num = 0;

    printf("\nHow many students ?: ");
    scanf("%d", &num);
    getchar();

    if (num >= 100) {
        printf("Not Enough space!\n");
        return 0;
    }

    for (int i = scount; i < scount + num; i++) {
        printf("\nStudent's Name: ");
        fgets(s[i].name, sizeof(s[i].name), stdin);
        s[i].name[strcspn(s[i].name, "\n")] = 0;

        printf("Student's ID: ");
        scanf("%d", &s[i].id);
        getchar();

        printf("Division: ");
        fgets(s[i].division, sizeof(s[i].division), stdin);
        s[i].division[strcspn(s[i].division, "\n")] = 0;

        printf("Student's GPA: ");
        scanf("%f", &s[i].gpa);
        getchar();
    }

    scount += num;

    printf("\n(%d)Student/s added successfully.\n", num);
    for (int i = 0; i < num; i++) {
        printf("\nStudent (%d)\n", i+1);
        printf("Student's Name: %s\n", s[i].name);
        printf("Student's ID: %d\n", s[i].id);
        printf("Division: %s\n", s[i].division);
        printf("Student's GPA: %.2f\n", s[i].gpa);
    }
}

int searchstudent() {

    int id = 0;

    if (scount == 0) {
        printf("\nNo student INFO found.\n");
        return 1;
    }

    printf("Enter the ID of the student: ");
    scanf("%d", &id);
    getchar();

    int nfound = 0;
    for (int i = 0; i < scount; i++) {
        if (id == s[i].id) {
            printf("\nStudent (%d)\n", i+1);
            printf("Student's Name: %s\n", s[i].name);
            printf("Student's ID: %d\n", s[i].id);
            printf("Division: %s\n", s[i].division);
            printf("Student's GPA: %.2f\n", s[i].gpa);
            nfound = 1;
            break;
        }
    }

    if (nfound == 0) {
        printf("\nStudent INFO is not found!\n");
    }
 
}

void showall() {

    if (scount == 0) {
        printf("\nNo Student INFO found.\n");
    } else {
        printf("\nAll Student/s INFO\n");
        for (int i = 0; i < scount; i++) {
            printf("\nStudent (%d)\n", i+1);
            printf("Student's Name: %s\n", s[i].name);
            printf("Student's ID: %d\n", s[i].id);
            printf("Division: %s\n", s[i].division);
            printf("Student's GPA: %.2f\n", s[i].gpa);
        }
    }
}

void sortsys() {

    float maxgpa = 0;
    float mingpa = 0;
    int nfound = 0;

    printf("Enter the Minimum GPA: ");
    scanf("%f", &mingpa);

    printf("Enter the Maximum GPA: ");
    scanf("%f", &maxgpa);

    for (int i = 0; i < scount; i++) {
        if (mingpa <= s[i].gpa && maxgpa >= s[i].gpa) {
            printf("\nStudent (%d)\n", i+1);
            printf("Student's Name: %s\n", s[i].name);
            printf("Student's ID: %d\n", s[i].id);
            printf("Division: %s\n", s[i].division);
            printf("Student's GPA: %.2f\n", s[i].gpa);
            nfound = 1;
        }
    }

    if (nfound == 0) {
        printf("\nDoesn't match any student INFO.\n");
    }

}

void deletestudent() {
    int id = 0;

    printf("Enter student ID: ");
    scanf("%d", &id);

    for (int i = 0; i < scount; i++) {
        if (id == s[i].id) {
            int num = i;
            for (int i = num; i < scount - 1; i++) {
                s[i] = s[i+1];
            }
            scount--;
            printf("\nStudent Deleted successfully!\n");
            return;
        }
    }
    printf("\nStudent ID not found.\n");
}

void saveinfo() {
    FILE *file = fopen ("student.txt", "w");

    if (file == NULL) {
        printf("\nError saving INFO!\n");
        return;
    }

    for (int i = 0; i < scount; i++) {
        fprintf(file, "\"%s\" %d %s %.2f\n", s[i].name, s[i].id, s[i].division, s[i].gpa);
    }

    printf("\nStudent data saved to student.txt successfully!\n");
    fclose(file);
}

void loadinfo() {
    FILE *file = fopen("student.txt", "r");

    if (file == NULL) {
        printf("\nNo previous data found - starting fresh.\n");
        return;
    }

    scount = 0;
    while (scount < 100 && fscanf(file, "\"%[^\"]\" %d %s %f", 
                  s[scount].name, &s[scount].id, 
                  s[scount].division, &s[scount].gpa) == 4) {
        scount++;
    }

    fclose(file);
    printf("\nLoaded %d students from file.\n", scount);
}
