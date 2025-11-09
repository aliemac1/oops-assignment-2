#include <iostream>
#include <cstring>
using namespace std;

// Employee class for TechSolutions company
class Employee {
private:
    char* name;
    int employeeID;
    double salary;
    
    static const char* companyName;
    static int totalEmployees;

public:
    // constructor using initializer list
    Employee(const char* empName, int id, double sal) : employeeID(id), salary(sal) {
        this->name = new char[strlen(empName) + 1];
        strcpy(this->name, empName);
        totalEmployees++;
        cout << "Constructor called for ID: " << this->employeeID << endl;
    }
    
    // copy constructor - deep copy
    Employee(const Employee& other) : employeeID(other.employeeID), salary(other.salary) {
        this->name = new char[strlen(other.name) + 1];
        strcpy(this->name, other.name);
        totalEmployees++;
        cout << "Copy Constructor called for ID: " << this->employeeID << endl;
    }
    
    // destructor to free memory
    ~Employee() {
        delete[] name;
        totalEmployees--;
        cout << "Destructor called for ID: " << employeeID << endl;
    }
    
    // display function - const because it doesn't modify anything
    void displayInfo() const {
        cout << "\n--- Employee Info ---" << endl;
        cout << "Company: " << companyName << endl;
        cout << "Name: " << name << endl;
        cout << "ID: " << employeeID << endl;
        cout << "Salary: $" << salary << endl;
        cout << "---------------------\n" << endl;
    }
    
    // setter for name - using this pointer
    void setName(const char* empName) {
        delete[] this->name;
        this->name = new char[strlen(empName) + 1];
        strcpy(this->name, empName);
    }
    
    // setter for salary - this pointer to differentiate
    void setSalary(double salary) {
        this->salary = salary;
    }
    
    // getters - const functions
    const char* getName() const {
        return this->name;
    }
    
    int getEmployeeID() const {
        return this->employeeID;
    }
    
    double getSalary() const {
        return this->salary;
    }
    
    // static function to show total employees
    static void showTotalEmployees() {
        cout << "\n================================" << endl;
        cout << "Total Employees in " << companyName << ": " << totalEmployees << endl;
        cout << "================================\n" << endl;
    }
    
    // helper function for shallow copy demo
    void clearName() {
        this->name = nullptr;
    }
    
    // for demonstrating shallow copy
    static Employee* makeShallowCopy(Employee* orig) {
        Employee* copy = new Employee("temp", 0, 0);
        delete[] copy->name;
        copy->name = orig->name;  // just copying pointer
        copy->employeeID = orig->employeeID;
        copy->salary = orig->salary;
        return copy;
    }
};

// initialize static members
const char* Employee::companyName = "TechSolutions";
int Employee::totalEmployees = 0;

// function to give raise - pass by value
void giveRaise(Employee emp, double amount) {
    cout << "\n[Pass by Value Function]" << endl;
    cout << "Giving raise to " << emp.getName() << endl;
    emp.setSalary(emp.getSalary() + amount);
    cout << "New salary in function: $" << emp.getSalary() << endl;
}

// function to give raise - pass by reference
void giveRaiseRef(Employee& emp, double amount) {
    cout << "\n[Pass by Reference Function]" << endl;
    cout << "Giving raise to " << emp.getName() << endl;
    emp.setSalary(emp.getSalary() + amount);
    cout << "New salary: $" << emp.getSalary() << endl;
}

// function that returns an object
Employee createEmployee(const char* name, int id, double salary) {
    cout << "\n[Returning Object from Function]" << endl;
    Employee newEmp(name, id, salary);
    return newEmp;
}

// demonstrating deep vs shallow copy
void deepVsShallowDemo() {
    cout << "\n\n================================" << endl;
    cout << "DEEP COPY vs SHALLOW COPY DEMO" << endl;
    cout << "================================\n" << endl;
    
    // deep copy demo
    cout << "Creating employee..." << endl;
    Employee* emp1 = new Employee("Usman Malik", 1001, 50000);
    emp1->displayInfo();
    
    cout << "\n--- Deep Copy Demo ---" << endl;
    Employee* deepCopy = new Employee(*emp1);
    
    cout << "\nChanging original name..." << endl;
    emp1->setName("Usman Modified");
    
    cout << "\nAfter modification:" << endl;
    cout << "Original: ";
    emp1->displayInfo();
    cout << "Deep Copy: ";
    deepCopy->displayInfo();
    
    cout << "Deep copy is independent!\n" << endl;
    
    delete emp1;
    delete deepCopy;
    
    // shallow copy demo
    cout << "\n--- Shallow Copy Demo ---" << endl;
    Employee* emp2 = new Employee("Bilal Sheikh", 1002, 60000);
    emp2->displayInfo();
    
    Employee* shallowCopy = Employee::makeShallowCopy(emp2);
    
    cout << "\nChanging original name..." << endl;
    emp2->setName("Bilal Modified");
    
    cout << "\nAfter modification:" << endl;
    cout << "Original: ";
    emp2->displayInfo();
    cout << "Shallow Copy: ";
    shallowCopy->displayInfo();
    
    cout << "Shallow copy is affected! Both share same memory.\n" << endl;
    
    // cleanup
    shallowCopy->clearName();
    delete emp2;
    delete shallowCopy;
}

int main() {
    cout << "\n================================" << endl;
    cout << "TechSolutions Employee System" << endl;
    cout << "================================\n" << endl;
    
    Employee::showTotalEmployees();
    
    // creating employees
    cout << "\n--- Creating Employees ---" << endl;
    Employee emp1("Ali Ahmed", 101, 75000);
    Employee emp2("Sarmad", 102, 65000);
    Employee emp3("Shahzaib Hassan", 103, 70000);
    
    emp1.displayInfo();
    emp2.displayInfo();
    emp3.displayInfo();
    
    Employee::showTotalEmployees();
    
    // dynamic allocation
    cout << "\n--- Dynamic Allocation ---" << endl;
    Employee* emp4 = new Employee("Zarrar Ali", 104, 80000);
    emp4->displayInfo();
    
    Employee::showTotalEmployees();
    
    // pass by value
    cout << "\n--- Pass by Value ---" << endl;
    cout << "Before: $" << emp1.getSalary() << endl;
    giveRaise(emp1, 5000);
    cout << "After: $" << emp1.getSalary() << endl;
    cout << "(Original unchanged)\n" << endl;
    
    // pass by reference
    cout << "\n--- Pass by Reference ---" << endl;
    cout << "Before: $" << emp2.getSalary() << endl;
    giveRaiseRef(emp2, 5000);
    cout << "After: $" << emp2.getSalary() << endl;
    cout << "(Original modified)\n" << endl;
    
    // returning object
    Employee emp5 = createEmployee("Hassan Raza", 105, 72000);
    emp5.displayInfo();
    
    Employee::showTotalEmployees();
    
    // copy constructor demo
    cout << "\n--- Copy Constructor Demo ---" << endl;
    Employee emp6 = emp3;
    emp6.displayInfo();
    
    cout << "Modifying original..." << endl;
    emp3.setName("Shahzaib Hassan Jr.");
    emp3.setSalary(75000);
    
    cout << "\nOriginal:" << endl;
    emp3.displayInfo();
    
    cout << "Copy:" << endl;
    emp6.displayInfo();
    
    cout << "Copy is independent!\n" << endl;
    
    Employee::showTotalEmployees();
    
    // deep vs shallow copy
    deepVsShallowDemo();
    
    // cleanup
    cout << "\n--- Cleanup ---" << endl;
    delete emp4;
    
    Employee::showTotalEmployees();
    
    cout << "\n================================" << endl;
    cout << "Program completed!" << endl;
    cout << "================================\n" << endl;
    
    return 0;
}