//
// Created by zincronit on 5/2/26.
//

#ifndef LAB04_2025_2_FUNCTIONS_HPP
#define LAB04_2025_2_FUNCTIONS_HPP

#include "Utils.hpp"

void open_output_file(std::ofstream& output_file, const char* file_path);
void open_input_file(std::ifstream& input_file, const char* file_path);
void read_data_channels_file(const char* file_path,
                             int* dates,
                             int* codes_ints,
                             char* codes_chars,
                             double* ratings,
                             int* rating_percentage,
                             int& size_channels);
void read_data_labels_file(const char* file_path,
                           int* labels_code,
                           int* labels_durations,
                           int& size_labels);

void verify_arrays_channels_file(const char* file_path,
                                 int* dates,
                                 int* codes_ints,
                                 char* codes_chars,
                                 double* ratings,
                                 int size_channels);
void verify_arrays_labels_file(const char* file_path,
                               int* labels_code,
                               int* labels_durations,
                               int size_labels);

void join_data(const char* file_path,
               int* codes_ints,
               char* codes_chars,
               double* ratings,
               int* rating_percentage,
               int size_channels,
               int* labels_code,
               int* labels_durations,
               int size_labels,
               int* total_plays_channels,
               int* total_times_channels,
               double* payments_channels,
               int* total_plays_labels,
               int* total_times_labels,
               double label_duration_rate);

void print_report(const char* output_file_path,
                  int* dates,
                  int* codes_ints,
                  char* codes_chars,
                  double* ratings,
                  int* rating_percentage,
                  int size_channels,
                  int* labels_code,
                  int* labels_durations,
                  int size_labels,
                  int* total_plays_channels,
                  int* total_times_channels,
                  double* payments_channels,
                  int* total_plays_labels,
                  int* total_times_labels,
                  double label_duration_rate);

#endif //LAB04_2025_2_FUNCTIONS_HPP
