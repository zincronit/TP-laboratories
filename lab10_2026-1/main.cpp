//
// Created by zincronit on 7/1/26.
//

#include "Library/Functions.hpp"

int main()
{
    List list;

    read_data_doctor_file("Data/doctors.csv", list);
    print_data_doctor("Reports/doctor_test_report.txt", list, false);
    read_data_attentions_file("Data/attentions.csv", list);
    update_care_revenue(list);
    print_report("Reports/report.txt", list);
    std::cout << list.doctors_count;
    return 0;
}
