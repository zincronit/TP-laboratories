//
// Created by zincronit on 4/20/26.
//

#ifndef LAB03_2025_2_FUNCTIONS_HPP
#define LAB03_2025_2_FUNCTIONS_HPP

#include "Utils.hpp"
void open_output_file(std::ofstream& output_file,
                      const char* file_path);

void open_input_file(std::ifstream& input_file,
                     const char* file_path);

void print_title(std::ofstream& fout,
                 const char* title,
                 const char* subtitles,
                 double label_rate);

void print_report(const char* output_file_path,
                  const char* input_label_path,
                  const char* input_channel_path,
                  const char* input_reproductions_path,
                  double label_rate);

#endif //LAB03_2025_2_FUNCTIONS_HPP
