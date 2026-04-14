#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Payroll{
public:
    float Get_gross_pay(float hours,float rate, char status);
    float Get_PAYE(float gross, float tax_credit, char PAYE_status);
    float Get_USC(float gross_pay);
    float Get_PRSI(float gross);
    float Get_Netpay();
    void Set_name(string n);
    void Print_payslip(int emp_no, int week);
    void payslip_method(string FName,string SName,float gross, float Paye,float Prsi,float usc);
//The public section is all the various pieces of information that the user will input upon running the program

private:
    float dm_PAYE;
    int dm_Week_no;
    char dm_PAYE_status;
    float dm_hours;
    float dm_SRCOP;
    float dm_rate;
    float dm_USC=0;
    float dm_gross;
    float dm_PRSI;
    float dm_net_pay;
    float dm_tax_credit;
    int dm_emp_no;
    string dm_name;

};

float Payroll::Get_gross_pay(float hours,float rate, char status)
{

    /* cout << "Enter Hours Worked: ";
    cin >> dm_hours;

    cout << "Enter Hourly Rate: ";
    cin >> dm_rate; */

    if (dm_rate < 13.50)
        {
            cout << "Hourly rate must be at least €13.50 - setting to €13.50.\n";
            dm_rate = 13.50;
            //Here, I am saying that €13.50 is the minimum working wage and that it must be changed if it is below that.
        }

        double convertedRate = (double) dm_rate;
    cout << "Converted rate to double = " << convertedRate << endl;
    dm_gross = dm_hours * dm_rate;
    return dm_gross;
    //I am asking the program to convert the gross pay to a double, which is a figure with a decimal point.
}

float Payroll::Get_PAYE(float gross, float tax_credit, char PAYE_status) {
    if (PAYE_status == 'S') {
        dm_SRCOP = 846.15;
        dm_tax_credit = 38.46;
    }else if (PAYE_status == 'C') {
        dm_SRCOP = 1019.23;
        dm_tax_credit = 72.11;
        //I am telling the program that the SRCOP and tax credits depend on whether the employee is single or part of a couple.
    }

    if (dm_gross <= dm_SRCOP) {
        dm_PAYE = dm_gross * 0.20;
    }else {
        dm_PAYE = (dm_SRCOP * 0.20) + ((dm_gross - dm_SRCOP) * 0.40);
        //I am telling the program how to calculate the PAYE tax depending on if the gross is less than the SRCOP or not.
    }

    dm_PAYE -= dm_tax_credit;
    if (dm_PAYE < 0)
        dm_PAYE = 0;
    return dm_PAYE;
    //I am not allowing the PAYE amount to be less than 0.
}

float Payroll::Get_USC(float gross_pay) {
    dm_USC = 0;
    if (gross_pay <= 231) {
        dm_USC = gross_pay * 0.005;

    } else if (gross_pay > 231 && gross_pay <= 495.38) {
        dm_USC = (gross_pay - 231) * 0.02 + 1.155;

    } else if (gross_pay > 495.38 && gross_pay <= 1347.00) {
        dm_USC = ((gross_pay - 495.38) * 0.03) + 1.155 + 5.287;

    } else {
        dm_USC = (gross_pay - 1347) * 0.08 + 1.155 + 5.287 + 25.54;
    }
    return dm_USC;
    //I am telling the program how to calculate the USC tax, depending on the gross pay at different amounts
}

float Payroll::Get_PRSI(float gross) {
    dm_PRSI = dm_gross * 0.04;
    return dm_PRSI;
    //I am asking the prgroam to calculate the PRSI and save it in the variable dm_PRSI.
}

float Payroll::Get_Netpay() {
    dm_net_pay = dm_gross - (dm_PAYE + dm_USC + dm_PRSI);
    return dm_net_pay;
    //I am telling the code how to calculate the employee's net pay after the taxes have been paid.
}


    void Payroll::Set_name(string n) {
    dm_name = n;
    }
    void Payroll::Print_payslip(int emp_no, int week) {
    dm_emp_no = emp_no;
    dm_Week_no = week;

    cout << " ---------------------------------------- " << endl;
    cout << "|" << setw(33) << "Rathmines IT Services" << setw(8) << "|" << endl;
    cout << "| Week No: " << setw(29) << dm_Week_no << " |" << endl;
    cout << "| Employee No: " << setw(25) << dm_emp_no << " |" << endl;
    cout << "| Name: " << setw(32) << dm_name << " |" << endl;
    cout << "|----------------------------------------|" << endl;
    cout << fixed << setprecision(2);
    cout << "| Gross Pay: " << setw(26) << dm_gross << " |" << endl;
    cout << "| PAYE:      " << setw(26) << dm_PAYE << " |" << endl;
    cout<<"| USC:         "<<setw(26)   <<dm_USC    <<"|"  <<endl;
    cout << "| PRSI:      " << setw(26) << dm_PRSI << " |" << endl;
    cout << " ---------------------------------------- " << endl;
    cout << "| Net Pay:   " << setw(26) << dm_net_pay << endl;
    cout << " ------------------------- " << endl;
    //I am asking the program to display various pieces of information onto a big table
}

void Payroll::payslip_method(string FName,string SName,float gross,float Paye,float prsi,float usc)
{
    cout << " --------------------------------------- " << endl;
    cout << "|" << setw(33) << "Rathmines IT Services" << setw(8) << "|" << endl;
    cout << "| Name: " << setw(32) << FName << " |" << endl;
    cout << "|----------------------------------------|" << endl;
    cout << fixed << setprecision(2);
    cout << "| Gross Pay: " << setw(26) << gross << "  |" << endl;
    cout << "| PAYE:       " << setw(26) << Paye << " |" << endl;
    cout<<"| USC:         "<< setw(26)  <<usc  <<"|"  <<endl;
    cout << "| PRSI:        " << setw(26) << prsi << " |" << endl;
    cout << "|-----------------------------------------|" << endl;
    cout << "| Net Pay:     " << setw(26) << gross - (Paye + usc + prsi) << " |" << endl;
    cout << " ----------------------------------------- " << endl;
    //I am asking the program to display a few more pieces of information
}


    int main1(){

   /* Payroll Emp_101;
    Emp_101.Set_name("Kim Bloggs");
    Emp_101.Get_gross_pay();
    Emp_101.Get_PAYE('S');
    Emp_101.Print_payslip(101, 48);
    cout << endl;

    Payroll Emp_102;
    Emp_102.Set_name("Joe Bloggs");
    Emp_102.Get_gross_pay();
    Emp_102.Get_PAYE('C');
    Emp_102.Print_payslip(102, 48);
    cout << endl;*/

    return 0;
    }


