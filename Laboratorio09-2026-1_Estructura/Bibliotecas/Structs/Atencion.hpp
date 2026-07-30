//
// Created by aml on 22/06/2026.
//

#ifndef LABORATORIO09_2026_1_ESTRUCTURA_ATENCION_HPP
#define LABORATORIO09_2026_1_ESTRUCTURA_ATENCION_HPP

#include "Hora.hpp"
#include "Fecha.hpp"
#include "Codigo.hpp"

struct Atencion {
    Fecha fecha;
    int codigoMedico;
    Hora duracion;
    Codigo paciente;
};

#endif //LABORATORIO09_2026_1_ESTRUCTURA_ATENCION_HPP