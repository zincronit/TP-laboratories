//
// Created by zincronit on 5/14/26.
//

#ifndef QUESTION_1_FUNCTIONS_HPP
#define QUESTION_1_FUNCTIONS_HPP

#include "Utils.hpp"

void open_output_file(std::ofstream& fout, const char* file_path);
void open_input_file(std::ifstream& fin, const char* file_path);

void print_report(const char* output_path,
                  const char* streams_path,
                  const char* categories_path,
                  const char* languages_path,
                  const char* channels_path);

#endif //QUESTION_1_FUNCTIONS_HPP
