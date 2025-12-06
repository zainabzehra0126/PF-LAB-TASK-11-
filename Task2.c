#include <stdio.h>
#include <string.h>

struct Transaction {
    char type[20];
    float amount;
    char date[30];
};

struct Account {
    int accNumber;
    char name[50];
    char type[20];
    float balance;
    char creationDate[30];
    char lastTransactionDate[30];
    struct Transaction history[100];
    int transactionCount;
};

float minBalance(char *type);
float interestRate(char *type);


int main() {
    int n;
    printf("Enter number of accounts: ");
    scanf("%d",&n);

    struct Account acc[n];
    int i;

    for(i=0;i<n;i++) {
        printf("\nEnter Account Number: ");
        scanf("%d",&acc[i].accNumber);

        printf("Enter Name: ");
        scanf(" %[^\n]", acc[i].name);

        do {
            printf("Enter Account Type (Savings/Current/Fixed): ");
            scanf("%s", acc[i].type);
        } while(
            strcmp(acc[i].type,"Savings")!=0 &&
            strcmp(acc[i].type,"Current")!=0 &&
            strcmp(acc[i].type,"Fixed")!=0
        );

        float minBal = minBalance(acc[i].type);

        do {
            printf("Enter Initial Balance (Minimum %.2f): ",minBal);
            scanf("%f",&acc[i].balance);
        } while(acc[i].balance < minBal);

        printf("Enter Account Creation Date: ");
        scanf(" %[^\n]", acc[i].creationDate);

        strcpy(acc[i].lastTransactionDate, acc[i].creationDate);
        acc[i].transactionCount = 0;
    }

    int choice;
    while(1) {
        printf("\n1. Deposit\n2. Withdraw\n3. Show Details\n4. Show History\n5. Apply Interest\n6. Exit\nEnter choice: ");
        scanf("%d",&choice);

        if(choice==1) {
            int accNo;
            float amt;
            printf("Enter Account Number: ");
            scanf("%d",&accNo);

            for(i=0;i<n;i++) {
                if(acc[i].accNumber == accNo) {
                    printf("Enter Amount: ");
                    scanf("%f",&amt);

                    acc[i].balance += amt;

                    strcpy(acc[i].history[acc[i].transactionCount].type, "Deposit");
                    acc[i].history[acc[i].transactionCount].amount = amt;

                    printf("Enter Deposit Date: ");
                    scanf(" %[^\n]", acc[i].history[acc[i].transactionCount].date);

                    strcpy(acc[i].lastTransactionDate, acc[i].history[acc[i].transactionCount].date);

                    acc[i].transactionCount++;
                    break;
                }
            }
        }

        else if(choice==2) {
            int accNo;
            float amt;
            printf("Enter Account Number: ");
            scanf("%d",&accNo);

            for(i=0;i<n;i++) {
                if(acc[i].accNumber == accNo) {
                    printf("Enter Amount: ");
                    scanf("%f",&amt);

                    if(acc[i].balance - amt >= minBalance(acc[i].type)) {
                        acc[i].balance -= amt;

                        strcpy(acc[i].history[acc[i].transactionCount].type, "Withdrawal");
                        acc[i].history[acc[i].transactionCount].amount = amt;

                        printf("Enter Withdrawal Date: ");
                        scanf(" %[^\n]", acc[i].history[acc[i].transactionCount].date);

                        strcpy(acc[i].lastTransactionDate, acc[i].history[acc[i].transactionCount].date);

                        acc[i].transactionCount++;
                    } 
                    else {
                        printf("Insufficient Balance\n");
                    }
                    break;
                }
            }
        }

        else if(choice==3) {
            int accNo;
            printf("Enter Account Number: ");
            scanf("%d",&accNo);

            for(i=0;i<n;i++) {
                if(acc[i].accNumber == accNo) {
                    printf("\nName: %s\nAccount Number: %d\nType: %s\nBalance: %.2f\nCreated: %s\nLast Transaction: %s\n",
                        acc[i].name, acc[i].accNumber, acc[i].type, acc[i].balance,
                        acc[i].creationDate, acc[i].lastTransactionDate);
                    break;
                }
            }
        }

        else if(choice==4) {
            int accNo;
            printf("Enter Account Number: ");
            scanf("%d",&accNo);

            for(i=0;i<n;i++) {
                if(acc[i].accNumber == accNo) {
                    int j;
                    for(j=0;j<acc[i].transactionCount;j++) {
                        printf("%s  %.2f  %s\n",
                               acc[i].history[j].type,
                               acc[i].history[j].amount,
                               acc[i].history[j].date);
                    }
                    break;
                }
            }
        }

        else if(choice==5) {
            int accNo;
            printf("Enter Account Number: ");
            scanf("%d",&accNo);

            for(i=0;i<n;i++) {
                if(acc[i].accNumber == accNo) {
                    float rate = interestRate(acc[i].type);
                    float interest = acc[i].balance * rate;
                    acc[i].balance += interest;

                    strcpy(acc[i].history[acc[i].transactionCount].type, "Interest");
                    acc[i].history[acc[i].transactionCount].amount = interest;

                    printf("Enter Interest Date: ");
                    scanf(" %[^\n]", acc[i].history[acc[i].transactionCount].date);

                    strcpy(acc[i].lastTransactionDate, acc[i].history[acc[i].transactionCount].date);

                    acc[i].transactionCount++;
                    break;
                }
            }
        }

        else if(choice==6) break;
    }

    return 0;
}


float minBalance(char *type) {
    if(strcmp(type,"Savings")==0) return 1000;
    if(strcmp(type,"Current")==0) return 5000;
    if(strcmp(type,"Fixed")==0) return 10000;
    return 0;
}

float interestRate(char *type) {
    if(strcmp(type,"Savings")==0) return 0.04;
    if(strcmp(type,"Fixed")==0) return 0.07;
    return 0;
}
