//
// Created by zincronit on 7/3/26.
//

#include "Library/Functions.hpp"


int main()
{
    List customers;

    read_data_customer_file("Data/customers.csv", customers);
    print_report("Reports/fist_report.txt", customers, "INITIAL CUSTOMERS LIST");
    read_accounts_file("Data/accounts.csv", customers);
    print_report("Reports/second_report.txt", customers, "INITIAL CUSTOMERS LIST AND ACCOUNTS");
    read_data_transactions_file("Data/transactions.csv", customers);
    update_customers(customers);
    print_report("Reports/third_report.txt", customers, "COMPLETE CUSTOMERS LIST");

    return 0;
}
