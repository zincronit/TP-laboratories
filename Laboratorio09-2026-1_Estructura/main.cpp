// Code = 20243419
// Name = ACEVEDO PARIONA SAMIN EDUARDO
// En este programa se leeran los archivos .csv
// con esto tendremos los structs de doctores y de atentiones
// con ellos vamos a imprimir el reporte solicitado

#include "Bibliotecas/Functions.hpp"

int main() {
    Medico *arrMedicos;
    int doctors_count = 0;

    read_data_doctors_file("ArchivosDeDatos/Medicos_TP_Lab9.csv",
                           arrMedicos,
                           doctors_count);

    print_data_doctors_file("ArchivosDeReporte/doctor_values.txt",
                            arrMedicos,
                            doctors_count);

    sort_doctors(arrMedicos, doctors_count);

    print_data_doctors_file("ArchivosDeReporte/sort_doctor_values.txt",
                            arrMedicos,
                            doctors_count);

    Atencion *arrAtenciones;
    int attentions_count = 0;

    read_data_attentions_file("ArchivosDeDatos/Atenciones_TP_Lab9.csv",
                              arrAtenciones,
                              attentions_count);

    print_data_attentions("ArchivosDeReporte/attentions_values.txt",
                          arrAtenciones,
                          attentions_count);

    print_report("ArchivosDeReporte/report.txt",
                  arrMedicos,
                  doctors_count,
                  arrAtenciones,
                  attentions_count);
    return 0;
}
