//
// Created by zincronit on 7/3/26.
//

#ifndef TEST_EXERCISE_BANK2_FUNCTIONS_HPP
#define TEST_EXERCISE_BANK2_FUNCTIONS_HPP

#include "Utils.hpp"
#include "Structs/Customer.hpp"
#include "Structs/List.hpp"

void open_output_file(std::ofstream& fout, const char* filepath);
void open_input_file(std::ifstream& fin, const char* filepath);
void print_line(std::ofstream& fout, int width, char c);
void print_spaces(std::ofstream& fout, int extra, int width);
void print_text(std::ofstream& fout, const char* text, int width);
char* read_string(std::ifstream& fin, char delimiter);
char* assign_string(const char* buffer);
int read_int(std::ifstream& fin, bool read_character);
double read_double(std::ifstream& fin, bool read_character);
char read_char(std::ifstream& fin, bool read_character);
void to_lower(char* string);
void camel_case(char* string);
char* create_name(const char* p_surname, const char* m_surname, const char* name);
void initialize_list(struct List& customers);
Customer assign_customer(struct Customer& c);
void insert_sort(struct List& customers, Customer& c);
void read_data_customer_file(const char* filepath, struct List& customers);
void print_report(const char* filepath, struct List& customers,const char* title);
void read_accounts_file(const char* filepath, struct List& customers);
void read_data_transactions_file(const char* filepath, struct List& customers);
void update_customers(struct List& customers);

#endif //TEST_EXERCISE_BANK2_FUNCTIONS_HPP
