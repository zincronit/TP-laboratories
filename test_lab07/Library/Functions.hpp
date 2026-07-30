//
// Created by zincronit on 6/7/26.
//

#ifndef TEST_LAB07_FUNCTIONS_HPP
#define TEST_LAB07_FUNCTIONS_HPP

#include "Utils.hpp"

void read_data_music_dataset_file(const char* file_path,
                                  char** artists,
                                  char** track_names,
                                  int* durations,
                                  char** genres,
                                  double* danceability,
                                  int& size);

void print_report(const char* file_path,
                  char** artists,
                  char** track_names,
                  int* durations,
                  char** genres,
                  double* danceability,
                  int size);

#endif //TEST_LAB07_FUNCTIONS_HPP