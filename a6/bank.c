#include "bank.h"

Bank* CreateBank(double money, double maxLoan,
                    double loanInterest, double transferFeeRate) {
    // Allocate bank
    Bank *bank = malloc(sizeof(Bank));
    assert(bank);
    // No accounts yet
    bank->accounts = NULL;
    bank->nAcc = 0;
    // Assign inputs
    bank->money = money;
    bank->maxLoan = maxLoan;
    bank->loanInterest = loanInterest;
    bank->transferFeeRate = transferFeeRate;

    return bank;
}

Account* OpenAccount(Bank *bank) {
    bank->nAcc++;
    bank->accounts = realloc(bank->accounts, sizeof(Account)*bank->nAcc);
    
    Account *account = malloc(sizeof(Account));
    assert(account);
    account->id = bank->nAcc;
    account->active = true;
    account->balance = 0;
    
    account->bank = bank;
    bank->accounts[bank->nAcc-1] = account;

    Loan loan = { .active = false, .amount = 0.0, .interest = 1.0 };
    account->loan = loan;

    return account;
}

void Deposit(double amount, Account *account) {
    if(account->active)
        account->balance += amount;
}

bool Withdraw(double amount, Account *account) {
    if(account->active && account->balance >= amount){
        account->balance -= amount;
        return true;
    }
    return false;
}

bool TakeLoan(double amount, Account *account) {
    if(account->active && amount <= account->bank->maxLoan){
        if(!account->loan.active){
            if(account->bank->money >= amount){
                account->bank->money -= amount;
                account->balance += amount;
                account->loan.amount = amount;
                account->loan.active = true;
                account->loan.interest = account->bank->loanInterest;
                return true;
            }
            return false;
        }
        else if(account->loan.amount <= account->bank->maxLoan){
            double addAmount;
            if(account->loan.amount + amount >= account->bank->maxLoan)
                addAmount = account->bank->maxLoan - account->loan.amount;
            else
                addAmount = amount;
            
            if(account->bank->money >= addAmount){
                account->bank->money -= addAmount;
                account->balance += addAmount;
                account->loan.amount += addAmount;
                return true;
            }
            return false;
        }
        return false;
    }
    return false;
}

bool PayLoan(Account *account) {
    if (account->active && account->loan.active){
        double toPay = account->loan.amount * account->loan.interest;
        if (account->balance >= toPay){
            account->balance -= toPay;
            account->bank->money += toPay;

            account->loan.active = false;
            account->loan.amount = 0.0;
            account->loan.interest = 1.0;

            return true;
        }
        return false;
    }
    return true;
}

bool Transfer(double amount, Account *sender, Account *receiver) {
    if (sender->active && receiver->active){
        if (sender->bank != receiver->bank){
            if (sender->balance >= amount + amount * sender->bank->transferFeeRate){
                sender->balance -= amount + amount * sender->bank->transferFeeRate;
                receiver->balance += amount;
                sender->bank->money += amount * sender->bank->transferFeeRate;
                return true;
            }
            return false;
        }
        if (sender->balance >= amount){
            sender->balance -= amount;
            receiver->balance += amount;
            return true;
        }
        return false;
    }
    return false;
}

bool CollectLoanPayments(Bank *bank) {
    bool canBePaid = true;
    for (int i = 0; i < bank->nAcc; i++){
        if (!PayLoan(bank->accounts[i]))
            canBePaid = false;
    }
    return canBePaid;
}

bool CloseAccount(Account *account) {
    if (account->loan.active){
        if (PayLoan(account)){
            account->active = false;
            account->balance = 0.0;
            return true;
        }
        return false;
    }
    account->active = false;
    account->balance = 0.0;
    return true;
}

Bank* ForceDestroyBank(Bank *bank) {
    // Check if bank exists
    if (!bank)
        return NULL;
    // Just free the memory
    for (int i = 0; i < bank->nAcc; i++) {
                  free(bank->accounts[i]);
    }
    free(bank->accounts);
        
    free(bank);
    bank = NULL;
    return NULL;
}

void ShowAccount(Account *account) {
    printf("Account #%d:\n", account->id);
    if (account->active) {
        printf("Balance: %.3f\n", account->balance);
        if (account->loan.active) {
            printf("Loaned %.3f with interest %f\n",
                account->loan.amount, account->loan.interest);
        }
    } else {
        printf("Inactive account\n");
    }
}

void ShowBank(Bank *bank) {
    printf("BANK:\n");
    printf("Total money in bank: %.3f\n", bank->money);
    printf("Maximum loan offered: %.3f\n", bank->maxLoan);
    printf("Interest for loans: %f\n", bank->loanInterest);
    printf("Fee for a money transfer: %f\n", bank->transferFeeRate);
    //printf("----------------\n");
    for (int i = 0; i < bank->nAcc; i++) {
        ShowAccount(bank->accounts[i]);
        printf("----------------\n");
    }
}

