//
// Created by aml on 22/06/2026.
//

#ifndef LABORATORIO09_2026_1_ESTRUCTURA_FUNCTIONS_HPP
#define LABORATORIO09_2026_1_ESTRUCTURA_FUNCTIONS_HPP

#include "Utils.hpp"
#include "Structs/Medico.hpp"
#include "Structs/Atencion.hpp"

void read_data_doctors_file(const char *file_path,
                            Medico *&d,
                            int &count);

void print_data_doctors_file(const char *file_path,
                             Medico *d,
                             int count);

void sort_doctors(Medico *d, int count);

void read_data_attentions_file(const char *file_path,
                               Atencion *&a,
                               int &count);

void print_data_attentions(const char *file_path,
                           Atencion *a,
                           int count);

void print_report(const char *file_path,
                  Medico *d,
                  int doctors_count,
                  Atencion *a,
                  int attentions_count);

#endif //LABORATORIO09_2026_1_ESTRUCTURA_FUNCTIONS_HPP
