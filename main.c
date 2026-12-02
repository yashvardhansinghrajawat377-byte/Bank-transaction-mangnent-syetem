#include <stdio.h>
#include <stdlib.h>

typedef struct Account {
    int accNo;
    char name[50];
    float balance;
    struct Account* next;
} Account;

typedef struct Txn {
    int accNo;
    char type;
    float amount;
    struct Txn* next;
} Txn;

Account* head = NULL;
Txn *front = NULL, *rear = NULL, *top = NULL;

Account* find_account(int no) {
    for (Account* a = head; a; a = a->next)
        if (a->accNo == no) return a;
    return NULL;
}

void create_account() {
    Account* n = malloc(sizeof(Account));
    printf("Enter account number: ");   scanf("%d", &n->accNo);
    printf("Enter name: ");             scanf("%49s", n->name);
    printf("Enter starting balance: "); scanf("%f", &n->balance);
    n->next = NULL;
    if (!head) head = n;
    else {
        Account* t = head;
        while (t->next) t = t->next;
        t->next = n;
    }
    printf("Account created!\n");
}

void show_accounts() {
    if (!head) { printf("No accounts yet.\n"); return; }
    for (Account* a = head; a; a = a->next)
        printf("AccNo: %d | Name: %s | Balance: %.2f\n", a->accNo, a->name, a->balance);
}

void print_txns(Txn* t) {
    if (!t) { printf("Nothing to show.\n"); return; }
    for (; t; t = t->next)
        printf("AccNo: %d | Type: %c | Amount: %.2f\n", t->accNo, t->type, t->amount);
}

void add_to_queue() {
    Txn* t = malloc(sizeof(Txn));
    printf("Enter account number: ");                   scanf("%d", &t->accNo);
    printf("Enter type (D = Deposit, W = Withdraw): "); scanf(" %c", &t->type);
    printf("Enter amount: ");                           scanf("%f", &t->amount);
    if (t->type == 'd') t->type = 'D';
    if (t->type == 'w') t->type = 'W';
    t->next = NULL;
    if (!rear) front = rear = t;
    else { rear->next = t; rear = t; }
    printf("Transaction added to queue.\n");
}

void process_transaction() {
    if (!front) { printf("No pending transactions.\n"); return; }

    Txn* t = front;
    front = front->next;
    if (!front) rear = NULL;

    Account* a = find_account(t->accNo);
    if (!a)
        printf("Account not found. Transaction cancelled.\n");
    else if (t->type != 'D' && t->type != 'W')
        printf("Wrong transaction type.\n");
    else if (t->type == 'W' && a->balance < t->amount)
        printf("Not enough balance. Transaction cancelled.\n");
    else {
        a->balance += (t->type == 'D') ? t->amount : -t->amount;
        t->next = top;
        top = t;
        printf("Transaction done. New balance: %.2f\n", a->balance);
        return;
    }
    free(t);
}

void undo_last() {
    if (!top) { printf("Nothing to undo.\n"); return; }

    Txn* h = top;
    top = top->next;

    Account* a = find_account(h->accNo);
    if (a) {
        a->balance += (h->type == 'D') ? -h->amount : h->amount;
        printf("Last transaction undone. New balance: %.2f\n", a->balance);
    }
    free(h);
}

int main() {
    int choice;
    do {
        printf("\n===== BANK TRANSACTION SYSTEM =====\n"
               "1. Create account\n"
               "2. Show all accounts\n"
               "3. Add transaction to queue\n"
               "4. Show pending transactions\n"
               "5. Process next transaction\n"
               "6. Undo last transaction\n"
               "7. Show transaction history\n"
               "0. Exit\n"
               "Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: create_account(); break;
            case 2: show_accounts(); break;
            case 3: add_to_queue(); break;
            case 4: print_txns(front); break;
            case 5: process_transaction(); break;
            case 6: undo_last(); break;
            case 7: print_txns(top); break;
            case 0: printf("Thank you!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}