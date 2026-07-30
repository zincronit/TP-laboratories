#include "Funcions.hpp"

void open_output_file(std::ofstream& output_file, const char* file_path)
{
    output_file.open(file_path);
    if (not output_file.is_open())
    {
        std::cout << "Error: file could not open  " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& input_file, const char* file_path)
{
    input_file.open(file_path);
    if (not input_file.is_open())
    {
        std::cout << "Error: file could not open  " << file_path << std::endl;
        std::exit(1);
    }
}

int read_time(std::ifstream& fin)
{
    int hh, mm, ss;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void print_text(std::ofstream& fout, const char* text, int width)
{
    fout << std::left << std::setw(width) << text;
}

void ignore_characters(std::ifstream& fin, char delimiter)
{
    char c;
    fin >> std::ws >> c;
    while (fin.get(c) and c != delimiter);
}


void read_data_doctors_file(const char* file_path,
                            int* codes_doctors,
                            double* rates_doctors,
                            int& size)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int code;
    while (true)
    {
        //80786   /ROSARIO MARIBEL YEP ZAVALETA/   Ginecologia   997.38
        fin >> code;
        if (fin.eof()) break;
        ignore_characters(fin, '/');
        ignore_characters(fin, ' ');
        fin >> rates_doctors[size];
        codes_doctors[size] = code;
        size++;
    }
    fin.close();
}

void print_arrays_doctors_file(const char* file_path,
                               int* codes_doctors,
                               double* rates_doctors,
                               int size)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << std::fixed << std::setprecision(2);
    fout << "INFORME DE ARRARY DEL DOCTOR_FILE" << std::endl;
    print_line(fout, 60, '=');
    print_text(fout, "COD. DOCTORES", 20);
    print_text(fout, "TARIFA ", 20);
    fout << std::endl;
    print_line(fout, 60, '-');
    for (int i = 0; i < size; i++)
    {
        fout << std::setw(20) << codes_doctors[i];
        fout << rates_doctors[i] << std::endl;
    }
    fout.close();
}

void read_data_medications_file(const char* file_path,
                                int* codes_medications,
                                double* cost_medications,
                                int& size)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int code;
    while (true)
    {
        //60509 AMPICILINA_125MG_SUSP_90ML   58.65
        fin >> code;
        if (fin.eof()) break;
        ignore_characters(fin, ' ');
        fin >> cost_medications[size];
        codes_medications[size] = code;
        size++;
    }
    fin.close();
}

void print_arrays_medications_file(const char* file_path,
                                   int* codes_medications,
                                   double* cost_medications,
                                   int size)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << std::fixed << std::setprecision(2);
    fout << "INFORME DE ARRARY DEL MEDICATION_FILE" << std::endl;
    print_line(fout, 60, '=');
    print_text(fout, "COD. MEDICINAS", 20);
    print_text(fout, "COSTO ", 20);
    fout << std::endl;
    print_line(fout, 60, '-');
    for (int i = 0; i < size; i++)
    {
        fout << std::setw(20) << codes_medications[i];
        fout << cost_medications[i] << std::endl;
    }
    fout.close();
}

int find_index_medicaments(int* codes_medicaments, int size, int code_medicament)
{
    for (int i = 0; i < size; i++)
    {
        if (codes_medicaments[i] == code_medicament) return i;
    }
    return NOT_FOUNDED;
}

int find_index_doctors(int* codes_doctors, int size, int code_doctor)
{
    for (int i = 0; i < size; i++)
    {
        if (codes_doctors[i] == code_doctor) return i;
    }
    return NOT_FOUNDED;
}

void update_arrays_doctors(int index_doctors, int index_medicament,
                           double* appointment_revenue,
                           double* medications_revenues,
                           double* totals_revenues_doctors,
                           int discount,
                           double* cost_medications)
{
    medications_revenues[index_doctors] += cost_medications[index_medicament] * (1 - discount / 200.0);
    totals_revenues_doctors[index_doctors] = appointment_revenue[index_doctors] + medications_revenues[index_doctors];
}


void upgrade_array_doctor(int admission_time, int discharge_time, double* appointment_revenue,
                          double* rates_doctors, int index_doctor, int discount, int* total_patients)
{
    if (index_doctor != NOT_FOUNDED)
    {
        int care_time;
        if (discharge_time > admission_time) care_time = discharge_time - admission_time;
        else care_time = 24 * 3600 - admission_time + discharge_time;
        appointment_revenue[index_doctor] += (care_time / 60.0) * rates_doctors[index_doctor] * (1 - discount / 100.0);
        total_patients[index_doctor] += 1;
    }
}

void update_arrays_medications(int index_medicament,
                               double* gross_revenue,
                               int* unit_solt,
                               double* insurance_discount,
                               int discount,
                               double* total_revenue, double* cost_medications)
{
    unit_solt[index_medicament] += 1;
    gross_revenue[index_medicament] += cost_medications[index_medicament];
    insurance_discount[index_medicament] = cost_medications[index_medicament] * (1 - discount / 200.0);
    total_revenue[index_medicament] = insurance_discount[index_medicament] + gross_revenue[index_medicament];
}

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
               int size_medications)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int number, code_patient, code_doctor, code_medicament, amount_medicament;
    int admission_time, discharge_time, index_doctor = 0, index_medicament = 0;
    char c;
    double discount;
    while (true)
    {
        bool with_medicaments = false;
        // 9/8/2023   63640178   35.11   9:43:25   11:01:02   30557
        fin >> number;
        if (fin.eof()) break;
        fin >> c >> number >> c >> number >> code_patient >> discount;
        admission_time = read_time(fin);
        discharge_time = read_time(fin);
        fin >> code_doctor;
        index_doctor = find_index_doctors(codes_doctors, size_doctors, code_doctor);

        upgrade_array_doctor(admission_time, discharge_time, appointment_revenue,
                             rates_doctors, index_doctor, discount, total_patients);
        // 24733   19   48039   15   96554   19   41403   16

        while (true)
        {
            //24733   19   48039   15   96554   19   41403   16
            fin.get(c);
            if (c == '\n' or fin.eof()) break;
            fin >> code_medicament >> amount_medicament;
            index_medicament = find_index_medicaments(codes_medications, size_medications, code_medicament);
            if (index_doctor != NOT_FOUNDED and index_medicament != NOT_FOUNDED)
            {
                with_medicaments = true;
                update_arrays_doctors(index_doctor, index_medicament,
                                      appointment_revenue,
                                      medications_revenues,
                                      totals_revenues_doctors,
                                      discount,
                                      cost_medications);
            }
            else std::cout << "not fount code doctor    " << code_doctor << std::endl;
            if (index_medicament != NOT_FOUNDED)
            {
                update_arrays_medications(index_medicament,
                                          gross_revenue,
                                          unit_solt,
                                          insurance_discount,
                                          discount,
                                          total_revenue, cost_medications);
            }
            else std::cout << "not fount code medicament    " << code_medicament << std::endl;
        }
        if (with_medicaments) patients_with_medications[index_doctor] += 1;
        else patients_without_medications[index_doctor] += 1;
    }
    fin.close();
}

void print_title(std::ofstream& fout)
{
    print_line(fout, LINE_WIDTH, '=');
    fout << std::right << std::setw((LINE_WIDTH + 20) / 2) << "EMPRESA DE SALUD S.A" << std::endl;
    fout << std::setw((LINE_WIDTH + 30) / 2) << "REGISTRO DE INGRESO POR MEDICO" << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_header_doctors(std::ofstream& fout)
{
    int width = LINE_WIDTH / COLUMNS;
    fout << std::left << "No. ";
    print_text(fout, "CODIGO DEL", width);
    print_text(fout, "TARIFA", width);
    print_text(fout, "INGRESOS POR", width);
    print_text(fout, "INGRESOS POR", width);
    print_text(fout, "TOTAL", width);
    print_text(fout, "PACIENTES ATENDIDOS", width);
    print_text(fout, "PACIENTES ATENDIDOS ", width);
    print_text(fout, "TOTAL DE PACIENTES", width);
    fout << std::endl;
    fout << std::setw(4) << "";
    print_text(fout, "MEDICO", 2 * width);
    print_text(fout, "LAS CITAS", width);
    print_text(fout, "MEDICAMENTOS", width);
    print_text(fout, "INGRESADO", width);
    print_text(fout, "CON MEDICINAS", width);
    print_text(fout, "SIN MEDICINAS", width);
    print_text(fout, "PACIENTES", width);
    fout << std::endl;
    print_line(fout, LINE_WIDTH, '-');
}

void totals_data_doctors(std::ofstream& fout,
                         double* appointment_revenue,
                         double* medications_revenues,
                         double* totals_revenues_doctors,
                         int* patients_with_medications,
                         int* total_patients,
                         int* patients_without_medications,
                         int size_doctors)
{
    int sum_appointment_revenue = 0, sum_medications_revenue = 0, sum_totals_revenue_doctors = 0,
        sum_patients_with_medications = 0,
        sum_total_patients = 0, sum_patients_without_medications = 0;
    int width = LINE_WIDTH / COLUMNS;
    for (int i = 0; i < size_doctors; i++)
    {
        sum_appointment_revenue += appointment_revenue[i];
        sum_medications_revenue += medications_revenues[i];
        sum_totals_revenue_doctors += totals_revenues_doctors[i];
        sum_patients_with_medications += patients_with_medications[i];
        sum_total_patients += total_patients[i];
        sum_patients_without_medications += patients_without_medications[i];
    }
    fout << "Totales: " << std::left << std::setw(2*width-4) << "" << std::setw(width) << sum_appointment_revenue
        << std::setw(width) << sum_medications_revenue << std::setw(width) << sum_totals_revenue_doctors
        << std::setw(width) << sum_patients_with_medications << std::setw(width) << sum_patients_without_medications
        << std::setw(width) << sum_total_patients << std::endl;
    print_line(fout, LINE_WIDTH, '=');

}

void print_data_doctors_and_totals(std::ofstream& fout,
                                   int* codes_doctors,
                                   double* rates_doctors,
                                   double* appointment_revenue,
                                   double* medications_revenues,
                                   double* totals_revenues_doctors,
                                   int* patients_with_medications,
                                   int* total_patients,
                                   int* patients_without_medications,
                                   int size_doctors)
{
    fout << std::fixed << std::setprecision(2);
    int width = LINE_WIDTH / COLUMNS;
    for (int i = 0; i < size_doctors; i++)
    {
        fout << std::right << std::setw(2) << std::setfill('0') << i + 1 << ")  " << std::setfill(' ') << std::left;
        fout << std::setw(width) << codes_doctors[i] << std::setw(width) << rates_doctors[i]
            << std::setw(width) << appointment_revenue[i] << std::setw(width) << medications_revenues[i]
            << std::setw(width) << totals_revenues_doctors[i] << std::setw(width) << patients_with_medications[i]
            << std::setw(width) << patients_without_medications[i] << std::setw(width) << total_patients[i];
        fout << std::endl;
    }
    print_line(fout, LINE_WIDTH, '-');
    totals_data_doctors(fout,
                          appointment_revenue,
                          medications_revenues,
                          totals_revenues_doctors,
                          patients_with_medications,
                          total_patients,
                          patients_without_medications,
                          size_doctors);
}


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
                  int size_medications)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    print_title(fout);
    print_header_doctors(fout);
    print_data_doctors_and_totals(fout,
                                  codes_doctors,
                                  rates_doctors,
                                  appointment_revenue,
                                  medications_revenues,
                                  totals_revenues_doctors,
                                  patients_with_medications,
                                  total_patients,
                                  patients_without_medications,
                                  size_doctors);
    print_headers_medications

}
