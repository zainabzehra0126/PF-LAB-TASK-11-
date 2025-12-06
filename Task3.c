#include <stdio.h>
#include <string.h>

#define MAX 100

struct Employee {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int jd, jm, jy;
    char phone[20];
    char email[50];
    int experience;
};

struct Employee emp[MAX];
int count = 0;
int cd, cm, cy;

int calcExp(int d, int m, int y);
void addEmployee();
void showAll() ;
void salaryStats();
void appraisal();
void searchDept();
void searchDes();
void searchExp();
void promotion();



int calcExp(int d, int m, int y) {
    int exp = cy - y;
    if (m > cm || (m == cm && d > cd)) exp--;
    if (exp < 0) exp = 0;
    return exp;
}

void addEmployee() {
    struct Employee e;
    printf("ID: "); scanf("%d", &e.id);
    printf("Name: "); scanf(" %[^\n]", e.name);
    printf("Department (IT HR Finance Marketing Operations): "); scanf("%s", e.department);
    printf("Designation (Intern Junior Senior Manager Director): "); scanf("%s", e.designation);
    printf("Salary: "); scanf("%f", &e.salary);
    printf("Joining date (dd mm yyyy): "); scanf("%d %d %d", &e.jd, &e.jm, &e.jy);
    printf("Phone: "); scanf("%s", e.phone);
    printf("Email: "); scanf("%s", e.email);
    e.experience = calcExp(e.jd, e.jm, e.jy);
    emp[count++] = e;
}

void showAll() {
    int i;
    for (i = 0; i < count; i++) {
        printf("\nID: %d\nName: %s\nDepartment: %s\nDesignation: %s\nSalary: %.2f\nExperience: %d years\nPhone: %s\nEmail: %s\n",
        emp[i].id, emp[i].name, emp[i].department, emp[i].designation, emp[i].salary,
        emp[i].experience, emp[i].phone, emp[i].email);
    }
}

void salaryStats() {
    char dep[20];
    float sum = 0;
    int c = 0, i;
    printf("Enter department: "); scanf("%s", dep);
    for (i = 0; i < count; i++) {
        if (strcmp(emp[i].department, dep) == 0) {
            sum += emp[i].salary;
            c++;
        }
    }
    if (c == 0) printf("No records\n");
    else printf("Total Salary: %.2f\nAverage Salary: %.2f\n", sum, sum/c);
}

void appraisal() {
    int id, pr, i;
    printf("Employee ID: "); scanf("%d", &id);
    printf("Performance (5-15): "); scanf("%d", &pr);
    for (i = 0; i < count; i++) {
        if (emp[i].id == id) {
            emp[i].salary += emp[i].salary * pr / 100.0;
            printf("Updated Salary: %.2f\n", emp[i].salary);
            return;
        }
    }
    printf("Not found\n");
}

void searchDept() {
    char dep[20];
    int i;
    printf("Department: "); scanf("%s", dep);
    for (i = 0; i < count; i++)
        if (strcmp(emp[i].department, dep) == 0)
            printf("%s (%d)\n", emp[i].name, emp[i].id);
}

void searchDes() {
    char des[20];
    int i;
    printf("Designation: "); scanf("%s", des);
    for (i = 0; i < count; i++)
        if (strcmp(emp[i].designation, des) == 0)
            printf("%s (%d)\n", emp[i].name, emp[i].id);
}


void searchExp() {
    int ex, i;
    printf("Minimum experience: "); scanf("%d", &ex);
    for (i = 0; i < count; i++)
        if (emp[i].experience >= ex)
            printf("%s (%d)\n", emp[i].name, emp[i].id);
}

void promotion() {
    int i;
    for (i = 0; i < count; i++)
        if (emp[i].experience > 3)
            printf("%s (%d) eligible for promotion\n", emp[i].name, emp[i].id);
}

int main() {
    int ch, i;
    printf("Enter current date (dd mm yyyy): ");
    scanf("%d %d %d", &cd, &cm, &cy);

    while (1) {
        printf("\n1 Add\n2 Show All\n3 Salary Stats\n4 Appraisal\n5 Search Dept\n6 Search Designation\n7 Search Experience\n8 Promotion List\n9 Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) addEmployee();
        else if (ch == 2) showAll();
        else if (ch == 3) salaryStats();
        else if (ch == 4) appraisal();
        else if (ch == 5) searchDept();
        else if (ch == 6) searchDes();
        else if (ch == 7) searchExp();
        else if (ch == 8) promotion();
        else if (ch == 9) break;
    }
    return 0;
}


