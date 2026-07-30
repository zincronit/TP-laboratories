// codigo : 20243419
// nombre: ACEVEDO PARIONA SAMIN EDUARDO
//en este programa se relacionaran varios datos que nos entregan, c
//reando arreglos para ello
//finalmente se imprimira un reporte con los datos obtenidos

#include "Bibliotecas/Functions.hpp"

int main() {
    // especiality
    int codes_especialies[MAX_ESPECIALITY]{};
    double rate_especialities[MAX_ESPECIALITY]{};
    int size_especialities = 0;


    // patients
    int codes_patients[MAX_PATIENTS]{};
    char sex_patients[MAX_PATIENTS]{};
    int ages_patients[MAX_PATIENTS]{};
    int size_patients = 0;

    read_data_especiality_file("ArchivosDeDatos/Especialidades_TP_L4.txt",
                               codes_especialies,
                               rate_especialities,
                               size_especialities);

    print_arrays_especialty_file("ArchivosDeReporte/reporte_especialidad.txt",
                                 codes_especialies,
                                 rate_especialities,
                                 size_especialities);
    read_data_patient_file("ArchivosDeDatos/Pacientes_TP_L4.txt",
                           codes_patients,
                           sex_patients,
                           ages_patients,
                           size_patients);
    print_arrays_patient_file("ArchivosDeReporte/reporte_patients.txt",
                              codes_patients,
                              sex_patients,
                              ages_patients,
                              size_patients);

    int diastolic_pressures[MAX_PATIENTS]{};
    int systolic_pressures[MAX_PATIENTS]{};
    double temperatures[MAX_PATIENTS]{};
    int hearts_frecuency[MAX_PATIENTS]{};
    int dates_attentions[MAX_PATIENTS]{};
    double payments_attentions[MAX_PATIENTS]{};

    join_data("ArchivosDeDatos/Triaje_TP_L4.txt",
               codes_especialies,
               rate_especialities,
                size_especialities,
                codes_patients,
                ages_patients,
                size_patients,
               diastolic_pressures,
               systolic_pressures,
               temperatures,
               hearts_frecuency,
                dates_attentions,
                payments_attentions);
    print_report("ArchivosDeReporte/reporte.txt",
                 codes_patients,
                 sex_patients,
                 ages_patients,
                 size_patients,
                 diastolic_pressures,
                 systolic_pressures,
                 temperatures,
                  hearts_frecuency,
                  dates_attentions,
                  payments_attentions);


    return 0;
}
