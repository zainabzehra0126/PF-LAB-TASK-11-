#include <stdio.h>
#include <string.h>

#define MAX 50

struct Student {
    char name[50];
    int roll;
    float marks[3];
    float percentage;
    char grade[3];
};

struct Student students[MAX];   
int count = 0;

void AddStudent();
void CalculatePercentageAndGrade(struct Student *studentsInfo);
void DisplayStudent(struct Student studentsInfo);
void SearchByRoll();
void SearchByName();
void FindByGrade();
void ClassAverage();
void DisplayRank();

int main() {
    int choice;
    do {
        printf("\nSTUDENT RECORD MENU\n");
        printf("Enter: \n");
        printf("1. To Add Student\n");
        printf("2. ToSearch by Roll Number\n");
        printf("3. To Search by Name\n");
        printf("4. To Find Students by Grade\n");
        printf("5. To Class Average & Above/Below Average\n");
        printf("6. To Display Ranking\n");
        printf("7. To Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: AddStudent(); break;
            case 2: SearchByRoll(); break;
            case 3: SearchByName(); break;
            case 4: FindByGrade(); break;
            case 5: ClassAverage(); break;
            case 6: DisplayRank(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }

    } while(choice != 7);

    return 0;
}

void AddStudent() {

    struct Student studentsInfo;   

    printf("\nEnter Student Name: ");
    getchar();
    fgets(studentsInfo.name, sizeof(studentsInfo.name), stdin);
    studentsInfo.name[strcspn(studentsInfo.name, "\n")] = 0;

    printf("Enter Roll Number: ");
    scanf("%d", &studentsInfo.roll);
    
	int i;
    for( i = 0; i < 3; i++) {
        do {
            printf("Enter marks of subject %d: ", i+1);
            scanf("%f", &studentsInfo.marks[i]);

            if(studentsInfo.marks[i] < 0 || studentsInfo.marks[i] > 100)
                printf("Marks must be between 0 and 100\n");

        } while(studentsInfo.marks[i] < 0 || studentsInfo.marks[i] > 100);
    }

    CalculatePercentageAndGrade(&studentsInfo);

    students[count++] = studentsInfo;

    printf("Student Added Successfully!\n");
}

void CalculatePercentageAndGrade(struct Student *studentsInfo) {

    float total = studentsInfo->marks[0] + studentsInfo->marks[1] + studentsInfo->marks[2];
    studentsInfo->percentage = total / 3.0;

    if(studentsInfo->percentage >= 90) 
	strcpy(studentsInfo->grade, "A+");
	
    else if(studentsInfo->percentage >= 80) 
	strcpy(studentsInfo->grade, "A");
    else if(studentsInfo->percentage >= 70) 
	strcpy(studentsInfo->grade, "B+");
    
	else if(studentsInfo->percentage >= 60)
	strcpy(studentsInfo->grade, "B");
    
	else if(studentsInfo->percentage >= 50)
	strcpy(studentsInfo->grade, "C");
    
	else strcpy(studentsInfo->grade, "F");
}

void DisplayStudent(struct Student studentsInfo) {

    printf("\nName: %s", studentsInfo.name);
    printf("\nRoll Number: %d", studentsInfo.roll);
    printf("\nMarks: %.1f, %.1f, %.1f", studentsInfo.marks[0], studentsInfo.marks[1], studentsInfo.marks[2]);
    printf("\nPercentage: %.2f", studentsInfo.percentage);
    printf("\nGrade: %s\n", studentsInfo.grade);
}

void SearchByRoll() {

    int roll;
    printf("\nEnter Roll Number: ");
    scanf("%d", &roll);

int i;
    for( i = 0; i < count; i++) {
        if(students[i].roll == roll) {
            DisplayStudent(students[i]);
            return;
        }
    }
    printf("Student Not Found.\n");
}

void SearchByName() {

    char name[50];
    printf("\nEnter Name to Search: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

	int i;
    for(i = 0; i < count; i++) {
        if(strcasecmp(students[i].name, name) == 0) {
            DisplayStudent(students[i]);
            return;
        }
    }
    printf("Student Not Found.\n");
}

void FindByGrade() {

    char grade[3];
    printf("\nEnter Grade to Search (A+, A, B+, B, C, F): ");
    scanf("%s", grade);

    int found = 0,i;
	
    for(i = 0; i < count; i++) {
        if(strcmp(students[i].grade, grade) == 0) {
            DisplayStudent(students[i]);
            found = 1;
        }
    }

    if(!found)
        printf("No students with grade %s\n", grade);
}

void ClassAverage() {

    if(count == 0) {
        printf("No records available.\n");
        return;
    }

    float sum = 0;
    int i;
    for(i = 0; i < count; i++)
        sum += students[i].percentage;

    float avg = sum / count;

    printf("\nClass Average = %.2f\n", avg);

    printf("\nStudents Above Average\n");
    

    for(i = 0; i < count; i++)
        if(students[i].percentage > avg)
            DisplayStudent(students[i]);

    printf("\nStudents Below Average\n");
    
    for(i = 0; i < count; i++)
        if(students[i].percentage < avg)
            DisplayStudent(students[i]);
}

void DisplayRank() {

    if(count == 0) {
        printf("No records available.\n");
        return;
    }

	int i,j;
    for(i = 0; i < count-1; i++) {
        for(j = i+1; j < count; j++) {
            if(students[j].percentage > students[i].percentage) {
                struct Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }

    printf("\nSTUDENT RANKS\n");

    for(i = 0; i < count; i++) {
        printf("\nRank %d:\n", i+1);
        DisplayStudent(students[i]);
    }
}

