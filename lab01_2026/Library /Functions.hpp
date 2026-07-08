//
// Created by zincronit on 4/17/26.
//

#ifndef LAB01_2026_FUNCTIONS_HPP
#define LAB01_2026_FUNCTIONS_HPP

#include "Utils.hpp"
void print_report(const char* input_file_path, const char* output_file_path, int start_date, int end_date);
void print_title(std::ofstream& fout, const char* title, const char* subtitle
                 , const char* subtitle2, int start_date, int end_date);
void open_input_file(std::ifstream& fin,const char* input_file_path);
void open_output_file(std::ofstream& fout,const char* output_file_path);


#endif //LAB01_2026_FUNCTIONS_HPP
