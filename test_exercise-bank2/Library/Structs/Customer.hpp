//
// Created by zincronit on 7/4/26.
//

#ifndef TEST_EXERCISE_BANK2_CUSTOMER_HPP
#define TEST_EXERCISE_BANK2_CUSTOMER_HPP

#include "Account.hpp"
struct Customer
{
    int dni;
    char* name;
    char type;
    Account* accounts;
    int accounts_count;
    double balance;
    int active_account_count;
    int inactive_account_count;
};

#endif //TEST_EXERCISE_BANK2_CUSTOMER_HPP
