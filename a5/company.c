#include <stdio.h>


#define MAX_EMPLOYEES 100

struct Employee {
    int id;
    int age;
    double salary;
};

void inputEmployees(struct Employee employees[], int n) {
    printf("Enter the details of %d employees:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Employee %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &employees[i].id);
        printf("Age: ");
        scanf("%d", &employees[i].age);
        printf("Salary: ");
        scanf("%lf", &employees[i].salary);
    }
}

void displayEmployees(struct Employee employees[], int n) {
    printf("Employee Details:\n");
    for (int i = 0; i < n; i++) {
        printf("Employee %d:\n", i + 1);
        printf("ID: %d\n", employees[i].id);
        printf("Age: %d\n", employees[i].age);
        printf("Salary: %.2lf\n", employees[i].salary);
    }
}

double averageSalary(struct Employee employees[], int n) {
    double total = 0;
    for(int i = 0; i < n; i++)
        total += employees[i].salary;
    return total/(double)n;
}

void youngestEmployee(struct Employee employees[], int n) {
    int youngestAge = employees[0].age;
    int youngestI = 0;
    for (int i = 1; i < n; i ++){
        if (employees[i].age < youngestAge){
            youngestAge = employees[i].age;
            youngestI = i;
        }
    }
    printf("Youngest Employee:\n");
    printf("ID: %d\n", employees[youngestI].id);
    printf("Age: %d\n", employees[youngestI].age);
    printf("Salary: %.2lf\n", employees[youngestI].salary);
}

int salaryInRange(struct Employee employees[], int n, double minSalary, double maxSalary) {
    int total = 0;
    for (int i = 0; i < n; i++){
        if ((minSalary <= employees[i].salary) && (maxSalary >= employees[i].salary))
            total++;
    }
    return total;
}

void salaryRaise(struct Employee employees[], int n, double increase) {
    for (int i = 0; i < n; i++)
        employees[i].salary *= (1 + increase);
}

/*
int main() {
    struct Employee employees[MAX_EMPLOYEES];
    int n;
    
    printf("Enter the number of employees (up to %d): ", MAX_EMPLOYEES);
    scanf("%d", &n);
    
    if (n <= 0 || n > MAX_EMPLOYEES) {
        printf("Invalid number of employees.\n");
        return 1;
    }
    
    inputEmployees(employees, n);
    displayEmployees(employees, n);
    
    double avgSal = averageSalary(employees, n);
    printf("Average Salary: %.2lf\n", avgSal);
    
    youngestEmployee(employees, n);
    
    double minSalary, maxSalary;
    printf("Enter the salary range:\n");
    printf("Minimum Salary: ");
    scanf("%lf", &minSalary);
    printf("Maximum Salary: ");
    scanf("%lf", &maxSalary);
    
    int count = salaryInRange(employees, n, minSalary, maxSalary);
    printf("Number of employees in the given salary range: %d\n", count);

    salaryRaise(employees, n, 0.05);
    printf("Salaries after 0.05 raise\n");
    displayEmployees(employees, n);
    
    return 0;
}
*/