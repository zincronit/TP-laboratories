//
// Created by zincronit on 5/17/26.
//

#ifndef QUESTION_2_FUNCTIONS_HPP
#define QUESTION_2_FUNCTIONS_HPP

#include "Utils.hpp"

void open_output_file(std::ofstream& fout, const char* file_path);
void open_input_file(std::ifstream& fin, const char* file_path);

void read_data_stream_file(const char* file_path,
                           int* stream_codes,
                           int* stream_durations,
                           int* language_codes,
                           char* char_codes,
                           int* int_codes,
                           int& size);

void print_arrays_stream(const char* file_path,
                         int* stream_codes,
                         int* stream_durations,
                         int* language_codes,
                         char* char_codes,
                         int* int_codes,
                         int size);

void read_join_data_channels_file(const char* file_path,
                                  int* stream_codes,
                                  int size,
                                  int* oldest_streams,
                                  int* newest_streams,
                                  double* avg_rating,
                                  double* avg_drop_off,
                                  int* reproduction_counts);

void find_max_min_duration(int& shortest_stream_duration,
                           int& longest_stream_duration,
                           int& max_code,
                           int& min_code,
                           int* stream_codes,
                           int* stream_durations,
                           int size);

void print_report(const char* file_path,
                  int* stream_codes,
                  int* stream_durations,
                  int* language_codes,
                  char* char_codes,
                  int* int_codes,
                  int size,
                  int* oldest_streams,
                  int* newest_streams,
                  double* avg_rating,
                  double* avg_drop_off,
                  int* reproduction_counts,
                  bool change_title,
                  bool whithout_resume,
                  int shortest_stream_duration,
                  int longest_stream_duration,
                  int max_stream_duration_code,
                  int min_stream_duration_code);

void bubble_sort(int* stream_codes,
                 int* stream_durations,
                 int* language_codes,
                 char* char_codes,
                 int* int_codes,
                 int size,
                 int* oldest_streams,
                 int* newest_streams,
                 double* avg_rating,
                 double* avg_drop_off,
                 int* reproduction_counts);

#endif //QUESTION_2_FUNCTIONS_HPP
