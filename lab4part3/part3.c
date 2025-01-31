#include <stdbool.h>
#include <stdio.h>

void printMenu(void) {
  printf("\n");
  printf("1. Show current balance\n");
  printf("2. Deposit amount\n");
  printf("3. Withdraw amount\n");
  printf("4. Exit\n");
}

int inputOption(void) {
  int option;
  do  {
    printf("Select an option (1-4): ");
    scanf("%d", &option);
  } while (option < 1 || option > 4);
  return option;
}

double inputAmount(void) {
  double amount;
  printf("\n");
  do {
    printf("Enter an amount: ");
    scanf("%lf", &amount);
  } while (amount <= 0);
  return amount;
}

int main(void) {
  int balance = 0;
  int option;
  printf("Welcome to the APS105 Virtual Bank!\n");
  do {
    printMenu();
    option = inputOption();
    if (option == 1) {
      printf("\nCurrent balance: $%d\n", balance);
    }
    else if (option == 2) {
      balance += inputAmount();
    }
    else if (option == 3) {
      double new_balance = balance - inputAmount();
      if (new_balance < 0.0) {
        printf("\nInsufficient funds\n");
      }
      else {
        balance = new_balance;
      }
    }
  } while (option != 4);
  printf("\nThank you for banking with us today!\n");
  return 0;
}
