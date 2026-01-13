/* 
 * Author: Dane Wilson 
 * Program: payroll.c
 */


#include <stdio.h>
#include <string.h>

#define NUM_EMPLOYEES 5

// funct consts

double calculateMonthlySales(double sales[], int size);
double calculateMonthlyProfit(double sales[], int size);
double calculateCommission(double sales);
double calculateBonus(double sales, int tenure);
double calculateFederalWithholding(double grossPay);
double calculateStateWithholding(double grossPay);
double calculateFICA(double grossPay);
double calculateNetPay(double grossPay, double fedWithholding, double stateWithholding, double fica);
void printMonthlyStatement(int month, int year, double totalSales, double totalProfit, double totalNetProfit,
                           double totalFederalWithholding, double totalStateWithholding, double totalFICA,
                           double totalNetPay, char *employeeNames[], double commissions[], double bonuses[],
                           double federalWithholdings[], double stateWithholdings[], double FICAs[],
                           double netPays[]);
char* convertMonthToString(int month);

int main() {
    int month, year;
    double sales[NUM_EMPLOYEES] = {0};
    int tenure[NUM_EMPLOYEES] = {0};

    // prompt month and year
    printf("Enter the numbered month and year of the report (MM YYYY): ");
    scanf("%d %d", &month, &year);

    // convert numbered month to string
    char *monthString = convertMonthToString(month);

    // prompt employee sales and tenure
    printf("Enter employee sales and tenure (separated by space), enter 0 0 to finish:\n");
    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        scanf("%lf %d", &sales[i], &tenure[i]);
    }

    // totals
    double totalSales = calculateMonthlySales(sales, NUM_EMPLOYEES);
    double totalProfit = calculateMonthlyProfit(sales, NUM_EMPLOYEES);
    double totalCommission = 0, totalBonus = 0, totalGrossPay = 0;
    double totalFederalWithholding = 0, totalStateWithholding = 0, totalFICA = 0, totalNetPay = 0;
    double netProfit = totalProfit;

    char *employeeNames[NUM_EMPLOYEES] = {"Employee A", "Employee B", "Employee C", "Employee D", "Employee E"};
    double commissions[NUM_EMPLOYEES];
    double bonuses[NUM_EMPLOYEES];
    double federalWithholdings[NUM_EMPLOYEES];
    double stateWithholdings[NUM_EMPLOYEES];
    double FICAs[NUM_EMPLOYEES];
    double netPays[NUM_EMPLOYEES];

    // calculate individual employee details
    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        commissions[i] = calculateCommission(sales[i]);
        bonuses[i] = calculateBonus(sales[i], tenure[i]);
        totalCommission += commissions[i];
        totalBonus += bonuses[i];
        totalGrossPay += (commissions[i] + bonuses[i]);

        federalWithholdings[i] = calculateFederalWithholding(commissions[i] + bonuses[i]);
        stateWithholdings[i] = calculateStateWithholding(commissions[i] + bonuses[i]);
        FICAs[i] = calculateFICA(commissions[i] + bonuses[i]);
        netPays[i] = calculateNetPay(commissions[i] + bonuses[i], federalWithholdings[i],
                                     stateWithholdings[i], FICAs[i]);
        totalFederalWithholding += federalWithholdings[i];
        totalStateWithholding += stateWithholdings[i];
        totalFICA += FICAs[i];
        totalNetPay += netPays[i];
    }

    // print monthly statement
    printMonthlyStatement(month, year, totalSales, totalProfit, netProfit, totalFederalWithholding,
                          totalStateWithholding, totalFICA, totalNetPay, employeeNames, commissions,
                          bonuses, federalWithholdings, stateWithholdings, FICAs, netPays);

    return 0;
}

//function for total monthly sales
double calculateMonthlySales(double sales[], int size) {
    double totalSales = 0;
    for (int i = 0; i < size; i++) {
        totalSales += sales[i];
    }
    return totalSales;
}

// function for total monthly profit
double calculateMonthlyProfit(double sales[], int size) {
    double totalProfit = 0;
    for (int i = 0; i < size; i++) {
        totalProfit += 0.45 * sales[i];
    }
    return totalProfit;
}

// function for commission for an employee
double calculateCommission(double sales) {
    return 0.125 * sales;
}

// function for bonus for an employee
double calculateBonus(double sales, int tenure) {
    double bonus = 0.1 * 0.45 * sales; // Standard bonus
    bonus += (0.05 * (tenure / 10)) * 0.45 * sales; // Tenure-based bonus
    return bonus;
}

// function for federal withholdings for an employee
double calculateFederalWithholding(double grossPay) {
    return 0.15 * grossPay;
}

// function for state withholdings for an employee
double calculateStateWithholding(double grossPay) {
    return 0.05 * grossPay;
}

// function for FICA for an employee
double calculateFICA(double grossPay) {
    return 0.075 * grossPay;
}

// function for net pay for an employee
double calculateNetPay(double grossPay, double fedWithholding, double stateWithholding, double fica) {
    return grossPay - fedWithholding - stateWithholding - fica;
}

// function to convert numberedc month to string
char* convertMonthToString(int month) {
    switch (month) {
        case 1:
            return "JANUARY";
        case 2:
            return "FEBRUARY";
        case 3:
            return "MARCH";
        case 4:
            return "APRIL";
        case 5:
            return "MAY";
        case 6:
            return "JUNE";
        case 7:
            return "JULY";
        case 8:
            return "AUGUST";
        case 9:
            return "SEPTEMBER";
        case 10:
            return "OCTOBER";
        case 11:
            return "NOVEMBER";
        case 12:
            return "DECEMBER";       
            default:
            return "INVALID";
    }
}

// function to print monthly statement
void printMonthlyStatement(month, year, totalSales, totalProfit, netProfit, totalFederalWithholding,
                          totalStateWithholding, totalFICA, totalNetPay, employeeNames, commissions,
                          bonuses, federalWithholdings, stateWithholdings, FICAs, netPays);
{
    double totalCommission = 0, totalBonus = 0; // stating totalCommission and totalBonus
    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        totalCommission += commissions[i]; // accumulating totalCommission
        totalBonus += bonuses[i]; // accumulating totalBonus
    }
    printf("\nMONTHLY STATEMENT (%s %d)\n", convertMonthToString(month), year);
    printf("===============================================================================\n");
    printf("Bloomington Skating Company\n");
    printf("Bloomington, IN\n");
    printf("Phone: (812)-855-0000\n");
    printf("MONTHLY SALES: $%.2lf\n", totalSales);
    printf("MONTHLY PROFIT: $%.2lf\n", totalProfit);
    printf("===============================================================================\n");
    printf("Name       Commission   Bonus       Fed W.       ST W.       FICA      Net Pay\n");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        printf("%-10s %-12.2lf %-11.2lf %-12.2lf %-11.2lf %-9.2lf %.2lf\n", employeeNames[i],
               commissions[i], bonuses[i], federalWithholdings[i], stateWithholdings[i], FICAs[i], netPays[i]);
    }
    printf("-------------------------------------------------------------------------------\n");
    printf("Total      %.2lf         %.2lf       %.2lf        %.2lf       %.2lf      %.2lf\n", totalCommission,
           totalBonus, totalFederalWithholding, totalStateWithholding, totalFICA, totalNetPay);
    printf("-------------------------------------------------------------------------------\n");
    printf("Net Profit (Profit + Bonus): %.2lf\n", totalProfit + totalBonus);
    printf("John Doe, Branch Manager\n\n");
}

