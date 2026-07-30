//
// Created by aml on 20/04/2026.
//

#ifndef LAB_02_ARCHIVOSDETEXTO_2026_1_FUNCTIONS_HPP
#define LAB_02_ARCHIVOSDETEXTO_2026_1_FUNCTIONS_HPP

#include "Utils.hpp"

void open_output_file(std::ofstream &output_file, const char *file_path);

void open_input_file(std::ifstream &input_file, const char *file_path);

void print_report(const char *output_file_path, const char *input_file_path, int start_date, int end_date);

void print_title(std::ofstream& fout,std::ifstream& fin, const char *title
                 , const char *subtitle, const char *subtitle2, int start_date, int end_date);
#endif //LAB_02_ARCHIVOSDETEXTO_2026_1_FUNCTIONS_HPP
