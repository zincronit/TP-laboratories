//
// Created by aml on 4/05/2026.
//

#ifndef INC_2026_1_LAB04_ARREGLOS_FUNCTIONS_HPP
#define INC_2026_1_LAB04_ARREGLOS_FUNCTIONS_HPP

#include "Utils.h"

void open_output_file(std::ofstream &output, const char *file_path);

void open_input_file(std::ifstream &input, const char *file_path);

void read_data_especiality_file(const char *file_path,
                                int *codes_especialies,
                                double *rate_especialities,
                                int &size_especialties);

void read_data_patient_file(const char *file_path,
                            int *codes_patients,
                            char *sex_patients,
                            int *ages_patients,
                            int &size_patients);

void print_arrays_especialty_file(const char *file_path,
                                  int *codes_especialies,
                                  double *rate_especialities,
                                  int size_especialities);

void print_arrays_patient_file(const char *file_path,
                               int *codes_patients,
                               char *sex_patients,
                               int *ages_patients,
                               int size_patients);

void join_data(const char *file_path,
               int *codes_especialies,
               double *rate_especialities,
               int size_especialties,
               int *codes_patients,
               int *ages_patients,
               int size_patients,
               int *diastolic_pressures,
               int *systolic_pressures,
               double *temperatures,
               int *hearts_frecuency,
               int *dates_attentions,
               double *payments_attentions);

void print_report(const char *file_path,
                  int *codes_patients,
                  char *sex_patients,
                  int *ages_patients,
                  int size_patients,
                  int *diastolic_pressures,
                  int *systolic_pressures,
                  double *temperatures,
                  int *hearts_frecuency,
                  int *dates_attentions,
                  double *payments_attentions);


#endif //INC_2026_1_LAB04_ARREGLOS_FUNCTIONS_HPP
