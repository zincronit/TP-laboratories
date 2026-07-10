//
// Created by zincronit on 4/25/26.
//

#ifndef LAB03_2024_1_FUNCTIONS_HPP
#define LAB03_2024_1_FUNCTIONS_HPP

#include "Utils.hpp"

void open_output_file(std::ofstream& output_file, const char* file_path);
void open_input_file(std::ifstream& input_file, const char* file_path);
void print_report(const char* output_file_path,
                  const char* input_doctor_file_path,
                  const char* input_appointments_file_path);


#endif //LAB03_2024_1_FUNCTIONS_HPP
