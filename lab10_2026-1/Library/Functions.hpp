//
// Created by zincronit on 7/1/26.
//

#ifndef LAB10_2026_1_FUNCTIONS_HPP
#define LAB10_2026_1_FUNCTIONS_HPP

#include "Utils.hpp"
#include "Structs/Doctor.hpp"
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
Time read_time(std::ifstream& fin, bool read_character);
Date read_date(std::ifstream& fin, bool read_character);
Code read_code(std::ifstream& fin, bool read_character);
void print_date(std::ofstream& fout, Date d, int width);
void print_time(std::ofstream& fout, Time t, int width);
void print_code(std::ofstream& fout, Code c, int width);
void to_lower(char* string);
void camel_case(char* string);
void initialize_list(struct List& list);
Doctor assign_doctor(Doctor& d);
void insert_sorted(struct List& list, const char* doctor_name);
void read_data_doctor_file(const char* filepath, struct List& list);
void print_data_doctor(const char* filepath, struct List& list, bool complete);
Node* find_node(struct List& list, int code);
void read_data_attentions_file(const char* filepath, struct List& list);
void update_care_revenue(struct List& list);
void print_attentions(std::ofstream& fout, Node* curr);
void print_statistics(std::ofstream& fout, struct Node* curr);
void print_header(std::ofstream& fout, Node* n, int i);
void print_report(const char* filepath, struct List& list);

#endif //LAB10_2026_1_FUNCTIONS_HPP
