//
// Created by zincronit on 4/20/26.
//

#include "Library/Functions.hpp"


int main()
{
    double label_rate;
    // std::cout << "Enter label rate: ";
    // std::cin >> label_rate;
    label_rate = 0.78;
    print_report("Report/report.txt",
                 "Data/Etiquetas.txt",
                 "Data/Canales.txt",
                 "Data/ReproduccionesDeEtiquetas.txt",
                 label_rate);
    return 0;
}