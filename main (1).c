
#include <stdio.h>
#include <string.h>

#define MAX 50

struct Loan
{
    int loanId;
    char name[50];
    float loanAmount;
    float interest;
    int months;
    float totalAmount;
    float paidAmount;
};

struct Loan loans[MAX];
int count = 0;
int nextLoanId = 1001;

// Create a new loan
void createLoan()
{
    if (count >= MAX)
    {
        printf("\nLoan limit reached!\n");
        return;
    }

    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", loans[count].name);

    printf("Enter Loan Amount: ");
    scanf("%f", &loans[count].loanAmount);

    printf("Enter Interest Rate (%%): ");
    scanf("%f", &loans[count].interest);

    printf("Enter Loan Duration (Months): ");
    scanf("%d", &loans[count].months);

    if (loans[count].loanAmount <= 0 ||
        loans[count].interest < 0 ||
        loans[count].months <= 0)
    {
        printf("\nInvalid loan details!\n");
        return;
    }

    loans[count].loanId = nextLoanId++;
    loans[count].totalAmount =
        loans[count].loanAmount +
        (loans[count].loanAmount *
         loans[count].interest / 100);

    loans[count].paidAmount = 0;

    printf("\nLoan Created Successfully!");
    printf("\nLoan ID: %d\n", loans[count].loanId);

    count++;
}

// Display all loans
void displayLoans()
{
    int i;

    if (count == 0)
    {
        printf("\nNo Loan Records Found!\n");
        return;
    }

    printf("\n--- LOAN DETAILS ---\n");

    for (i = 0; i < count; i++)
    {
        printf("\nLoan ID: %d", loans[i].loanId);
        printf("\nCustomer Name: %s", loans[i].name);
        printf("\nLoan Amount: %.2f", loans[i].loanAmount);
        printf("\nInterest: %.2f%%", loans[i].interest);
        printf("\nTotal Amount: %.2f", loans[i].totalAmount);
        printf("\nPaid Amount: %.2f", loans[i].paidAmount);
        printf("\nRemaining Amount: %.2f\n",
        loans[i].totalAmount - loans[i].paidAmount);
    }
}

// Search loan
void searchLoan()
{
    int id, i;

    printf("\nEnter Loan ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (loans[i].loanId == id)
        {
            printf("\nLoan Found!");
            printf("\nCustomer Name: %s", loans[i].name);
            printf("\nLoan Amount: %.2f", loans[i].loanAmount);
            printf("\nTotal Amount: %.2f", loans[i].totalAmount);
            printf("\nPaid Amount: %.2f", loans[i].paidAmount);
            printf("\nBalance: %.2f\n",
            loans[i].totalAmount - loans[i].paidAmount);
            return;
        }
    }

    printf("\nLoan Not Found!\n");
}

// Repay loan
void repayLoan()
{
    int id, i;
    float amount;

    printf("\nEnter Loan ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (loans[i].loanId == id)
        {
            float balance =
                loans[i].totalAmount - loans[i].paidAmount;

            if (balance <= 0)
            {
                printf("\nLoan Already Paid!\n");
                return;
            }

            printf("Remaining Amount: %.2f\n", balance);
            printf("Enter Repayment Amount: ");
            scanf("%f", &amount);

            if (amount <= 0 || amount > balance)
            {
                printf("\nInvalid Repayment Amount!\n");
                return;
            }

            loans[i].paidAmount += amount;

            printf("\nRepayment Successful!");
            printf("\nRemaining Balance: %.2f\n",
            loans[i].totalAmount - loans[i].paidAmount);
            return;
        }
    }

    printf("\nLoan Not Found!\n");
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n       LOAN MANAGEMENT SYSTEM");
        printf("\n================================");
        printf("\n1. Create New Loan");
        printf("\n2. Display All Loans");
        printf("\n3. Search Loan");
        printf("\n4. Repay Loan");
        printf("\n5. Exit");
        printf("\n================================");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createLoan();
                break;

            case 2:
                displayLoans();
                break;

            case 3:
                searchLoan();
                break;

            case 4:
                repayLoan();
                break;

            case 5:
                printf("\nThank You!");
                printf("\nExiting Loan Management System...\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 5);

    return 0;
}
