

/*
 *    CSE 1202 Lab Project
 *    Project ID - P-04
 *
 *        Title: Simple Banking Transaction System
 *    Objective: Develop a basic banking application for deposits, withdrawals and balance inquiries.
 *
 *         Name: Fatin Ilham
 */


#include <stdio.h>
#include <string.h>


//####################################
/*
 *    Prototyped functions
 */
void decorationMessage(const int type, double *balance);
void toLowerCase(char array[], const int arraySize);
void getInitialBalance(double *number); // To accept initial balance
int getTransactionChoice(double *balance);
int depositMoney(double *balance);
int withdrawMoney(double *balance);
void displayBalance(double *balance);
void getTransactionAmount(int opType, double *input);
int confirmFunc(int opType, double *mainBalance, double *opAmount);
void displayTransactionMessage(const int actionType, double *currentBalance, double *actionAmount);

//####################################








//####################################
/*
 *    Main function
 */
int main() // Program Start
{

    double balance = 0; // Declare balance
    getInitialBalance(&balance); // To ask the initial balance 
                                 // For opening account
    do {

        switch (getTransactionChoice(&balance)) // Gets transaction choice
        {                                       // until correct
                                                // And returns choice

        case 1:
            depositMoney(&balance); // If user chose to deposit
            break;

        case 2:
            withdrawMoney(&balance); // If user chose to withdraw
            break;

        case 3:
            displayBalance(&balance); // If user wants to know their balance
            break;

        case 4:
            decorationMessage(4, &balance); // To Quit
            return 0; // Program end

        default:
            break;
        }

    } while (1);

    return 0; // Program end with EXTRA CONFIRMATION
}

//####################################








//####################################
/*
 *    Defined functions
 */

void getInitialBalance(double *number) // To accept inital balance
{
    decorationMessage(99, 0); // Boilerplate welcome

    do {
        printf("Enter a balance to start\n");
        printf("Balance: ");
        scanf("%lf", number);
        printf("\n");

        if (*number < 0) { // Invalid value fallback

            *number = 0.0;
            decorationMessage(-1, 0); // Notify user for negative value

        } else {

            break;

        }

    } while (1);
}

int depositMoney(double *balance)
{
    double depositAmount = 0;
    displayBalance(balance); // Notify user about their balance

    do {
        getTransactionAmount(1, &depositAmount); // To get deposit amount

        if (depositAmount > 0) {
            
            if (confirmFunc(1, balance, &depositAmount)) // First take confirmation,
            {                                            // Then proceed

                *balance = (*balance) + depositAmount; // Balance increase

                displayTransactionMessage(1, balance, &depositAmount); // Display Transaction receipt
                return 1;

            } else {

                printf("\n");

            }

        } else if (!depositAmount) {

            return 0;

        } else {

            decorationMessage(-2, 0); // Negative value error

        }

    } while (1);
}

int withdrawMoney(double *balance)
{
    double withdrawAmount = 0;
    displayBalance(balance); // Notify user about their balance

    do {
        getTransactionAmount(2, &withdrawAmount); // To get withdraw amount

        if (withdrawAmount > 0 && withdrawAmount <= *balance) {

            if (confirmFunc(2, balance, &withdrawAmount)) { // First take confirmation,
                                                            // Then decrease

                *balance = (*balance) - withdrawAmount; // Decrease balance

                displayTransactionMessage(2, balance, &withdrawAmount); // Display transaction receipt

                return 1;

            } else {

                printf("\n");

            }

        } else if (!withdrawAmount) {

            return 0;

        } else if (withdrawAmount > *balance) {

            decorationMessage(-3, 0); // If balance doesn't
                                      // hold enough money to withdraw as requested
        } else {

            decorationMessage(-2, 0); // Show that user doesn't have money
                                      // to withdraw as requested
        }

    } while (1);
}

int confirmFunc(int opType, double *mainBalance, double *opAmount) // For confirmations
{
    printf("\nConfirm ");

    switch (opType)
    {
        case 1:
            printf("deposit?\n");
            printf("  Balance Before: %0.3lf\n", *mainBalance);
            printf("  Deposit money: %0.3lf\n", *opAmount);
            printf("  Balance after deposit: %0.3lf\n\n", (*mainBalance) + (*opAmount));
            printf("Type \"YES\" to confirm: ");
            break;

        case 2:
            printf("withdraw?\n");
            printf("  Balance Before: %0.3lf\n", *mainBalance);
            printf("  Withdraw money: %0.3lf\n", *opAmount);
            printf("  Balance after withdraw: %0.3lf\n\n", (*mainBalance) - (*opAmount));
            printf("Type \"YES\" to confirm: ");
            break;

        default:
            break;
    }

    char confInput[64];
    scanf(" %63[^\n]", confInput); // Only stores upto 63 chars inside confInput character array
                                   // This is enough for storing yes / YES

    toLowerCase(confInput, strlen(confInput)); // Change all upperccase letter to lowercase
                                               // for the confInput array

    if (!(strcmp(confInput, "yes"))) // Listens for confirmation
    {
        return 1;
    }

    return 0;
}

int getTransactionChoice(double *balance)  // To get transaction choice
{
    int choice = 0;

    do {
        decorationMessage(0, balance);

        scanf("%d", &choice);

        switch (choice)
        {
            case 1: // For deposit
                printf("\n  Deposit Selected\n\n");
                return choice;

            case 2: // For withdraw
                printf("\n  Withdraw Selected\n\n");
                return choice;

            case 3: // To show balance
                return choice;

            case 4: // To quit
                return choice;

            default: // Fallback for Invalid choice
                decorationMessage(10000, 0);
                break;
        }

    } while (1);
}

void displayBalance(double *balance) // To display balance
{
    printf("\n\n  Your Current balance is: $%0.3lf\n\n", *balance);
}

void displayTransactionMessage(const int actionType, double *currentBalance, double *actionAmount)
{
    printf("\n");
    decorationMessage(100, 0);
    printf("\n  Operation Completed Successfully");
    switch (actionType)
    {
        case 1:
            printf("\n  Operation Type: Deposit\n");
            printf("\n  Amount deposited: %lf\n", *actionAmount);
            break;

        case 2:
            printf("\n  Operation Type: Withdraw\n");
            printf("\n  Amount withdrawn: %lf\n", *actionAmount);
            break;

        default:
            return;
    }

    printf("\n  Current Balance: %lf\n\n", *currentBalance);
    decorationMessage(100, 0);
    printf("\n\n");
}

void getTransactionAmount(int opType, double *input)
{
    switch (opType) // Output based on transaction choice (Deposit / withdraw)
    {
        case 1: // If user wants to deposit
            printf("Enter deposit amount [Enter 0 to quit]: ");
            scanf("%lf", input);
            printf("\n");
            break;

        case 2: // If user wants to withdraw
            printf("Enter withdraw amount [Enter 0 to cancel]: ");
            scanf("%lf", input);
            printf("\n");
            break;
            
        default:
            break;
    }
}


// To make an array lowercase
void toLowerCase(char array[], const int arraySize) // Array decays (Arrays by default
{                                                   // pass as pointers/reference)
                                                    // So, nothing to return
    for (int i = 0; i < arraySize; i++)
    {
        if (array[i] >= 'A' && array[i] <= 'Z')
        {
            //printf("\na(%d) - A(%d) = %d\n", 'a', 'A', 'a' - 'A'); // Debug code
            //printf("'%c' converted to ", array[i]); // Debug code

            array[i] = array[i] + 32;

            //printf("'%c'\n", array[i]); // Debug code
            
        }
        
    }
    
}

void decorationMessage(const int messageType, double *balance) // Boilerplate templates to print
{                                                              // on console
    switch (messageType)
    {
        case -3:
            printf("\nINSUFFICIENT BALANCE...\n\n");
            break;

        case -2:
            printf("Value cannot be negative\n");
            printf("Try Again...\n\n");
            break;

        case -1:
            printf("Cannot create account with debt\n");
            printf("Try Again...\n\n");
            break;

        case 0:
            decorationMessage(100, 0); // Just to draw line (Recursive Function)
            printf("######  BANK OF BENGAL  ######\n");
            decorationMessage(100, 0); // Just to draw line (Recursive Function)

            printf("\n");
            printf("Current Balance: %0.3lf\n", *balance);
            printf("\n");
            printf("Choices:\n");
            printf("  1. Deposit Money\n");
            printf("  2. Withdraw Money\n");
            printf("  3. Show Balance\n");
            printf("  4. Quit\n");
            printf("Choice: ");
            break;

        case 1:
            printf("Enter amount to deposit:");
            printf("AMOUNT: ");
            break;

        case 2:
            printf("Enter amount to Withdraw:");
            printf("AMOUNT: ");
            break;

        case 3:
            displayBalance(balance);
            break;

        case 4:
            printf("\n");
            decorationMessage(100, 0);
            printf("#########   BYE BYE   ########\n");
            decorationMessage(100, 0);
            printf("\n");
            break;

        case 99:
            printf("\n");
            printf("Welcome!!!\n");
            break;

        case 100:
            printf("##############################\n"); // Just line
            break;

        default:
            printf("\nInvalid INPUT\n");
            printf("Try Again...\n\n");
            break;
    }
}

//####################################
