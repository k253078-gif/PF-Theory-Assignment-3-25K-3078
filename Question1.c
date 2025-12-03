#include <stdio.h>

double calculateRepayment(double loan, double interestRate, int years,double installment, double extraPayment, int currentYear) {

    if (loan <= 0 || years == 0) {
        if (loan <= 0)
            printf("\nLoan fully repaid before completion of term!\n");
        return 0;
    }

    // Yearly Interest 
    loan = loan * (1 + interestRate / 100);

    //Compute Total Payment for this year 
    double totalPayment = installment + extraPayment;

    // Prevent overpayment 
    if (loan < totalPayment)
        totalPayment = loan;

    // Deduct the payment 
    loan -= totalPayment;

    // Display yearly status 
    printf("Year %d: Paid = %.2lf | Remaining Loan = %.2lf\n",
           currentYear, totalPayment, loan);

    // Recursive call for next year 
    return totalPayment + 
           calculateRepayment(loan, interestRate, years - 1,installment, extraPayment, currentYear + 1);
}

int main() {
    double loan, interestRate, installment, extraPayment;
    int years;

    printf("Enter initial loan amount: ");
    scanf("%lf", &loan);

    printf("Enter yearly interest rate (in %%): ");
    scanf("%lf", &interestRate);

    printf("Enter number of years: ");
    scanf("%d", &years);

    printf("Enter fixed yearly installment: ");
    scanf("%lf", &installment);

    printf("Enter extra yearly payment (if any, 0 if none): ");//extra payment feature
    scanf("%lf", &extraPayment);

    printf("\n----- Loan Repayment Schedule -----\n");
    double totalRepayment = calculateRepayment(loan, interestRate, years, installment, extraPayment, 1);

    printf("\n--------------------------------------\n");
    printf("Total amount repaid over %d years = %.2lf\n", years, totalRepayment);
    printf("--------------------------------------\n");

    return 0;
}

/*Recursion is used here because each recursive call represents one year and the function carries the loan value after every interest and payment.
This allows the fuctin to keep track of the loan after every year.*/

/*We can further extend the program by adding an extrapayment parameter as done above*/ 

//Recursion is better for incremental calculations because the fuction can also handle extra parameters



