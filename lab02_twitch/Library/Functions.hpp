//
// Created by zincronit on 4/14/26.
//

#ifndef LAB02_TWITCH_FUNCTIONS_HPP
#define LAB02_TWITCH_FUNCTIONS_HPP

#include "Utils.hpp"
void open_output_file(std::ofstream& fout, const char* file_path);
void open_input_file(std::ifstream& fin, const char* file_path);
int read_date();
void print_title(std::ofstream& fout, const char* title, const char* subtitle, const char* subtitle2, const char* subtitle3,
                 const char* subtitle4, int start_date, int end_date, double viewer_rate, double minute_rate);
void print_report(const char* output_file_path, const char* input_file_path, int start_date, int end_date,
                  double viewer_rate, double minute_rate);


#endif //LAB02_TWITCH_FUNCTIONS_HPP
