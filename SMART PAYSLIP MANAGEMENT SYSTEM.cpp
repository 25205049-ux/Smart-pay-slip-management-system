#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;
class Employee
{
protected:
    int employeeID;
    string name;
    string designation;
    double baseSalary;
public:
    virtual ~Employee() {}
    virtual void input()
    {
        cout<<"Enter Employee ID: ";
        cin>>employeeID;
        cout<<"Enter Name: ";
        cin>>name;
        cout<<"Enter Designation: ";
        cin>>designation;
        cout<<"Enter Base Salary: ";
        cin>>baseSalary;
    }
    virtual double calculateSalary()
    {
        return baseSalary;
    }
    int getID() { return employeeID; }
    string getName() { return name; }
};
class RegularEmployee : public Employee
{
    int overtimeHours;
    double overtimeRate;
public:
    void input() override
    {
        Employee::input();
        cout<<"Enter Overtime Hours: ";
        cin>>overtimeHours;
        cout<<"Enter Overtime Rate: ";
        cin>>overtimeRate;
    }
    double calculateSalary() override
    {
        return baseSalary + (overtimeHours * overtimeRate);
    }
};
class ContractEmployee : public Employee
{
    double allowance;
public:
    void input() override
    {
        Employee::input();
        cout<<"Enter Allowance: ";
        cin>>allowance;
    }
    double calculateSalary() override
    {
        return baseSalary + allowance;
    }
};
class Payslip
{
public:
    int payslipID, empID;
    double bonus, deduction, netSalary;
    string name, type;
    void generate(Employee *e, string t)
    {
        empID = e->getID();
        name = e->getName();
        type = t;
        cout<<"Enter Payslip ID: ";
        cin>>payslipID;
        cout<<"Enter Bonus: ";
        cin>>bonus;
        cout<<"Enter Deduction: ";
        cin>>deduction;
        netSalary = e->calculateSalary() + bonus - deduction;
        display();
        saveToFile();
    }
    void display()
    {
        cout<<"\n--- PAYSLIP ---\n";
        cout<<"Payslip ID: "<<payslipID<<endl;
        cout<<"Emp ID: "<<empID<<endl;
        cout<<"Name: "<<name<<endl;
        cout<<"Type: "<<type<<endl;
        cout<<"Net Salary: "<<netSalary<<endl;
    }
    void saveToFile()
    {
        ofstream file("payslip.txt", ios::app);
        file<<"--- PAYSLIP ---\n";
        file<<"Payslip ID: "<<payslipID<<"\n";
        file<<"Emp ID: "<<empID<<"\n";
        file<<"Name: "<<name<<"\n";
        file<<"Type: "<<type<<"\n";
        file<<"Net Salary: "<<netSalary<<"\n";
        file<<"----------------------\n";
        file.close();
        cout<<"Saved to file successfully!\n";
    }
};
class PayrollSystem
{
    vector<Employee*> employees;
public:
    void addEmployee()
    {
        int choice;
        cout<<"1. Regular\n2. Contract\nEnter choice: ";
        cin>>choice;
        Employee *e;
        if(choice==1)
            e = new RegularEmployee();
        else
            e = new ContractEmployee();
        e->input();
        employees.push_back(e);
        cout<<"Employee Added!\n";
    }
    void generatePayslip()
    {
        int id;
        cout<<"Enter Employee ID: ";
        cin>>id;
        for(auto e : employees)
        {
            if(e->getID() == id)
            {
                Payslip p;
                string type = (dynamic_cast<RegularEmployee*>(e)) ? "Regular" : "Contract";
                p.generate(e, type);
                return;
            }
        }
        cout<<"Employee Not Found\n";
    }
    void viewAllPayslipsFromFile()
    {
        ifstream file("payslip.txt");
        if(!file)
        {
            cout<<"No file found!\n";
            return;
        }
        string line;
        cout<<"\n--- ALL PAYSLIPS FROM FILE ---\n";
        while(getline(file, line))
        {
            cout<<line<<endl;
        }
        file.close();
    }
};
bool login(string u, string p)
{
    string user, pass;
    cout<<"Username: ";
    cin>>user;
    cout<<"Password: ";
    cin>>pass;
    return (user==u && pass==p);
}
int main()
{
    PayrollSystem system;
    int choice;
    while(true)
    {
        cout<<"\nSMART PAYROLL SYSTEM\n";
        cout<<"1. Admin\n2. Finance\n3. Employee\n4. Exit\n";
        cin>>choice;
        if(choice==1)
        {
            if(login("admin","123"))
            {
                system.addEmployee();
            }
            else
            {
                cout<<"Invalid Login!\n";
            }
        }
        else if(choice==2)
        {
            if(login("finance","123"))
            {
                int ch;
                cout<<"1. Generate Payslip\n2. View File Data\n";
                cin>>ch;
                if(ch==1)
                    system.generatePayslip();
                else if(ch==2)
                    system.viewAllPayslipsFromFile();
            }
            else
            {
                cout<<"Invalid Login!\n";
            }
        }
        else if(choice==3)
        {
            if(login("emp","123"))
            {
                system.viewAllPayslipsFromFile();
            }
            else
            {
                cout<<"Invalid Login!\n";
            }
        }
        else
        {
            break;
        }
    }
}
