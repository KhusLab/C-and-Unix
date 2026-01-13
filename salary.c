/* 
 * Author: Dane Wilson
 * Program: Salary
 * This porgram will output the salaray range based on how long you are employed and what position you hold such as a 10 month Faculty or 12 month Faculty member.
 */

#include <stdio.h>
#include <stdlib.h>

void main(void) {
    
    // Create floats for every variable needed to store all of the inputed values
    float admnAnnlSal = 0, staffAnnlSal = 0, staffOvrtmHrs = 0, hrlyPayRate = 0, hrlyHours = 0, hrlyTemp = 0, adjCrdts = 0, regFacAnnlSal = 0, regFacOvrldCrdts = 0, TAcourses = 0, TAhrs = 0, TAtemp = 0;

    char jobType; // Variable to store the inputted job type
    float tempVal = 0; // Temporary variable to store first number inputted 
    float extraHours = 0; // Temporary variable to store second number inputted
    // Counter variables for each job type
    int aCount = 0;
    int sCount = 0;
    int hCount = 0;
    int jCount = 0;
    int rCount = 0;
    int tCount = 0;
    
    // Variables to eliminate magic numbers
    float monthsInYear = 12.00;
    float hoursInWeek = 40.00;
    float weeksInMonth = 4.00;



    // Printing the first line for the user to input their info
    printf("Please enter pay information:\n(for help type '?')\n");
    // Create the infinite loop using (1) 
    while (1) {
        // Scan the job type and the first and second variables 
        scanf(" %c", &jobType);
    
        // If statement for the user if they need help with the format to input their info
        if (jobType == '?') {
            printf("Please enter your info in this format:\n");
            printf("Administrators: 'A' (annual salary)\n");
            printf("Staff: 'A' (annual salary) (number of overtime hours)\n");
            printf("Hourly: 'H' (hourly pay) (total hours worked this month)\n");
            printf("Adjunct Faculty: 'J' (number of credits taught this month)\n");
            printf("RegularFaculty: 'R' (annual salary) (number of credits of overload)\n");
            printf("Teaching Assistants: 'T' (number of courses) (total hours this month)\n");
        }
        
        // If statement to quit inputting info and to print the statement
        if (jobType == 'Q' || jobType == 'q') {
            break;
        }


        // Create the switch loop that goes through each job type and adds to the respective
        // variable and counts how many times each job type is used
        switch (jobType) {

            case 'A':
                scanf(" %f", &tempVal);
                admnAnnlSal += tempVal;
                aCount++;
                break;

            case 'S':
                scanf(" %f", &tempVal);
                scanf(" %f", &extraHours);
                staffAnnlSal += tempVal;
                if (extraHours >= 10) {
                    staffOvrtmHrs += (((((tempVal / monthsInYear) / weeksInMonth) / hoursInWeek) * 1.5) * 10);
                } else if (extraHours < 10) {
                    staffOvrtmHrs += (((((tempVal / monthsInYear) / weeksInMonth) / hoursInWeek) * 1.5) * extraHours);
                }
                sCount++;
                break;

            case 'H':
                scanf(" %f", &tempVal);
                scanf(" %f", &extraHours);
                hrlyPayRate += tempVal;
                if (extraHours > 100) {
                    hrlyHours += (tempVal * 80) + ((tempVal * 1.25) * 20);
                    hrlyTemp += 80 * tempVal;
                } else if (extraHours <= 100 && extraHours > 80) {
                    hrlyHours += (tempVal * 80) + ((extraHours - 80) * (tempVal * 1.25));
                    hrlyTemp += 80 * tempVal;
                } else {
                    hrlyHours += tempVal * extraHours;
                    hrlyTemp +=  tempVal * extraHours;
                }
                hCount++;
                break;

            case 'J':
                scanf(" %f", &tempVal);
                adjCrdts += tempVal;
                jCount++;
                break;

            case 'R':
                scanf(" %f", &tempVal);
                scanf(" %f", &extraHours);
                regFacAnnlSal += tempVal;
                regFacOvrldCrdts += extraHours;
                rCount++;
                break;

            case 'T':
                scanf(" %f", &tempVal);
                scanf(" %f", &extraHours);
                TAcourses += tempVal;
                
                if (extraHours > (tempVal * 40) && ((tempVal * 8) - (extraHours - 40)) < 0) {
                    TAhrs += 40 + (tempVal * 8);
                    TAtemp += 40;
                }  else {
                    TAhrs += extraHours;
                    TAtemp += extraHours;
                } 

                tCount++;
                break;

        } 
    }   
    
    // Admin salary and pay
    float monthlyAdminSalary = admnAnnlSal / monthsInYear; // Admins monthly salary
    float avgMAS = (aCount == 0) ? 0 : monthlyAdminSalary / aCount; // Admins average monthly salary
    float avgAdmSal = avgMAS; // Admins average pay
    
    // Staff salary and pay
    float staffHrlyPay = ((staffAnnlSal / monthsInYear) / weeksInMonth) / hoursInWeek; // Staff hourly pay
    float monthlyStaffSal = staffAnnlSal / monthsInYear; // Staff monthly salary
    float avgMSS = (staffAnnlSal / 12) / sCount; // Staff average salary
    float staffAvgOvrtm = staffOvrtmHrs / sCount;
    float staffPay = staffAvgOvrtm + avgMSS; // Staff total pay


    // Hourly salary and pay
    float avgHourlySal = hrlyTemp / hCount; // Hourly total salary
    float avgHourlyPay = hrlyHours / hCount; // Hourly average pay

    // Adjunct salary
    float avgJsal = ((adjCrdts / jCount) / 3) * (8500 / 5); // Adjunct average salary 

    // Regular salary and pay
    float avgRegSal = ((regFacAnnlSal / 10) / rCount); // Regular average salary
    float avgRegPay = avgRegSal + (regFacOvrldCrdts * ((8500.00 / 3 ) / 5) / rCount); // Regular average pay

    // TA salary and pay
    float TAhrlyPay = (((2500 / 5) / weeksInMonth) / 10); // TA hourly pay
    float TAavgPay = (TAhrlyPay * TAhrs) / tCount; // TA average pay
    float TAavgSal = ((TAtemp * TAhrlyPay) / tCount); // TA average salary

    // Finally, print all of the average salaries and pays in a statement that labels everything
    printf("Format: Job Type, Average Salary, Average Pay\n");
    printf("- Administrator %.2f %.2f\n", avgMAS, avgAdmSal);
    printf("- Staff %.2f %.2f\n", avgMSS, staffPay);
    printf("- Hourly %.2f %.2f\n", avgHourlySal, avgHourlyPay);
    printf("- Adjunct Faculty %.2f %.2f\n", avgJsal, avgJsal);
    printf("- Regular Faculty %.2f %.2f\n", avgRegSal, avgRegPay);
    printf("- Teaching Assistants %.2f %.2f\n", TAavgSal, TAavgPay);
}