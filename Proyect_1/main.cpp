#include "Library/Funcions.hpp"


int main()
{
    // Doctors
    int codes_doctors[MAX_DOCTORS]{};
    double rates_doctors[MAX_DOCTORS]{};
    double appointment_revenue[MAX_DOCTORS]{};
    double medications_revenues[MAX_DOCTORS]{};
    double totals_revenues_doctors[MAX_DOCTORS]{};
    int patients_with_medications[MAX_DOCTORS]{};
    int total_patients[MAX_DOCTORS]{};
    int patients_without_medications[MAX_DOCTORS]{};
    int size_doctors = 0;

    // Medications
    int codes_medications[MAX_MEDICATIONS]{};
    double cost_medications[MAX_MEDICATIONS]{};
    double gross_revenue[MAX_MEDICATIONS]{};
    int unit_solt[MAX_MEDICATIONS]{};
    double insurance_discount[MAX_MEDICATIONS]{};
    double total_revenue[MAX_MEDICATIONS]{};
    int size_medications = 0;

    read_data_doctors_file("Data/Doctors.txt",
                           codes_doctors,
                           rates_doctors,
                           size_doctors);
    read_data_medications_file("Data/Medications.txt",
                               codes_medications,
                               cost_medications,
                               size_medications);


    print_arrays_doctors_file("Report/report_doctors.txt",
                              codes_doctors,
                              rates_doctors,
                              size_doctors);
    print_arrays_medications_file("Report/report_medications.txt",
                                  codes_medications,
                                  cost_medications,
                                  size_medications);

    join_data("Data/Appointments.txt",
                codes_doctors,
                rates_doctors,
                appointment_revenue,
                medications_revenues,
                totals_revenues_doctors,
                patients_with_medications,
                total_patients,
                patients_without_medications,
                size_doctors,
                codes_medications,
                cost_medications,
                gross_revenue,
                unit_solt,
                insurance_discount,
                total_revenue,
                size_medications);


    print_report("Report/report.txt",
                 codes_doctors,
                 rates_doctors,
                 appointment_revenue,
                 medications_revenues,
                 totals_revenues_doctors,
                 patients_with_medications,
                 total_patients,
                 patients_without_medications,
                 size_doctors,
                 codes_medications,
                 cost_medications,
                 gross_revenue,
                 unit_solt,
                 insurance_discount,
                 total_revenue,
                 size_medications);

    return 0;
}
