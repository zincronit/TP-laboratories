//
// Created by zincronit on 5/9/26.
//

#ifndef LAB05_2025_2_FUNCTIONS_HPP
#define LAB05_2025_2_FUNCTIONS_HPP

#include "Utils.hpp"

void open_output_file(std::ofstream& fout, const char* file_path);
void open_input_file(std::ifstream& fin, const char* file_path);

void read_streams_file(const char* file_path,
                       int* codes_streams,
                       int* durations_streams,
                       int* languages_streams,
                       char* codes_char_categories,
                       int* codes_int_categories,
                       int& size_streams);
void print_data_streams_file(const char* file_path,
                             int* codes_streams,
                             int* durations_streams,
                             int* languages_streams,
                             char* codes_char_categories,
                             int* codes_int_categories,
                             int size_streams);

void read_date_channels_file(const char* file_path,
                             int* codes_streams,
                             int* old_date,
                             int* new_date,
                             double* avg_rating,
                             double* avg_drop_off,
                             int* number_plays,
                             int size_streams);

void print_report(const char* file_path,
                  int* codes_streams,
                  int* durations_streams,
                  int* languages_streams,
                  char* codes_char_categories,
                  int* codes_int_categories,
                  int& size_streams,
                  int* old_date,
                  int* new_date,
                  double* avg_rating,
                  double* avg_drop_off,
                  int* number_plays,
                  bool change_title,
                  bool resume);

void selection_sort(int* codes_streams,
                    int* durations_streams,
                    int* languages_streams,
                    char* codes_char_categories,
                    int* codes_int_categories,
                    int& size_streams,
                    int* old_date,
                    int* new_date,
                    double* avg_rating,
                    double* avg_drop_off,
                    int* number_plays);

#endif //LAB05_2025_2_FUNCTIONS_HPP
