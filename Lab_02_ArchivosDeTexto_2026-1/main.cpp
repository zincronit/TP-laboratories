// nombre: ACEVEDO PARIONA SAMIN EDUARDO
// codigo: 20243419
//este es un programa en el cual armaremos un reporte con los registros de la atenioes
// y luego haremos cuadros estadisticos y lo imprimiremos

#include "Bibliotecas/Functions.hpp"


int main() {
    int start_date = 20230405, end_date = 20230407;
    print_report("ArchivoDeReporte/Reporte.txt"
                 , "ArchivosDeDatos/ClinicaDeUrgencias_TP_L2.txt", start_date, end_date);
    return 0;
}
