#include <stdio.h>

float calculateRepayment(float loan, float interestRate, float installment, int year, int totalYears)
{
    if(loan <= 0 || year > totalYears)
        return 0;

    loan = loan + (loan * interestRate / 100);
    loan -= installment;

    if(loan < 0)
        loan = 0;

    printf("Year %d: Remaining Loan = %.2f\n", year, loan);

    return installment + calculateRepayment(
        loan,
        interestRate,
        installment,
        year + 1,
        totalYears
    );
}

int main()
{
    float loan = 100000;
    float interest = 5;
    int years = 3;

    float installment = loan / years;
    printf("LOAN REPAYMENT SCHEDULE\n");

    float totalPaid = calculateRepayment(
        loan,
        interest,
        installment,
        1,
        years
    );
    printf("\nTotal Amount Paid = %.2f\n", totalPaid);

    return 0;
}
