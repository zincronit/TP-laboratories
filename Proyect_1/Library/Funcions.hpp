//
// Created by zincronit on 4/7/26.
//

#ifndef PROYECT_1_FUNCIONS_HPP
#define PROYECT_1_FUNCIONS_HPP

#include "Utils.hpp"

void open_output_file(std::ofstream& output_file, const char* file_path);
void open_input_file(std::ifstream& input_file, const char* file_path);

void read_data_doctors_file(const char* file_path,
                            int* codes_doctors,
                            double* rates_doctors,
                            int& size);
void read_data_medications_file(const char* file_path,
                                int* codes_medications,
                                double* cost_medications,
                                int& size);

void print_arrays_doctors_file(const char* file_path,
                               int* codes_doctors,
                               double* rates_doctors,
                               int size);

void print_arrays_medications_file(const char* file_path,
                                   int* codes_medications,
                                   double* cost_medications,
                                   int size);

void join_data(const char* file_path,
               int* codes_doctors,
               double* rates_doctors,
               double* appointment_revenue,
               double* medications_revenues,
               double* totals_revenues_doctors,
               int* patients_with_medications,
               int* total_patients,
               int* patients_without_medications,
               int size_doctors,
               int* codes_medications,
               double* cost_medications,
               double* gross_revenue,
               int* unit_solt,
               double* insurance_discount,
               double* total_revenue,
               int size_medications);

void print_report(const char* file_path,
               int* codes_doctors,
               double* rates_doctors,
               double* appointment_revenue,
               double* medications_revenues,
               double* totals_revenues_doctors,
               int* patients_with_medications,
               int* total_patients,
               int* patients_without_medications,
               int size_doctors,
               int* codes_medications,
               double* cost_medications,
               double* gross_revenue,
               int* unit_solt,
               double* insurance_discount,
               double* total_revenue,
               int size_medications);

#endif //PROYECT_1_FUNCIONS_HPP
