#include "Functions.hpp"

void open_output_file(std::ofstream& output_file, const char* file_path)
{
    output_file.open(file_path);
    if (not output_file.is_open())
    {
        std::cout << "Error: Unable to open file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& input_file, const char* file_path)
{
    input_file.open(file_path);
    if (not input_file.is_open())
    {
        std::cout << "Error: Unable to open file " << file_path << std::endl;
        std::exit(1);
    }
}


void print_space(std::ofstream& fout, int extra_length, int width)
{
    for (int i = 0; i < width - extra_length; ++i) fout.put(' ');
}


int read_date(std::ifstream& fin)
{
    int dd, mm, yy;
    char c;
    fin >> dd >> c >> mm >> c >> yy;
    return yy * 10000 + mm * 100 + dd;
}

void print_date(std::ofstream& fout, int date)
{
    fout << std::right << std::setfill('0') << std::setw(2) << date % 100 << '/'
        << std::setw(2) << (date / 100) % 100 << '/'
        << date / 10000 << std::left << std::setfill(' ');
    print_space(fout, DATE_LENGTH, LINE_WIDTH / COLUMNS);
}

int read_time(std::ifstream& fin)
{
    int ss, mm, hh;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

void print_time(std::ofstream& fout, int time)
{
    fout << std::right << std::setfill('0') << std::setw(2) << time / 3600 << ':'
        << std::setw(2) << (time % 3600) / 60 << ':'
        << std::setw(2) << time % 60 << std::left << std::setfill(' ');
    print_space(fout, TIME_LENGTH, LINE_WIDTH / COLUMNS);
}

void read_print_name_doctor(std::ofstream& fout, std::ifstream& fin)
{
    int size = 0;
    bool Mayus = true;
    char c;
    fin >> std::ws;
    while (true)
    {
        // EDGAR_MUNOZ_VERGEL
        fin.get(c);
        if (c == ' ') break;
        // if (Mayus) c += (c >= 'a' and c <= 'z') * 32;
        // Mayus = false;
        // if (c == '_')
        // {
        //     c = ' ';
        //     Mayus = true;
        // }
        // size++;
        // fout.put(c);
        if (c == '_')
        {
            c = ' ';
            Mayus = true;
        }
        else
        {
            if (c >= 'A' && c <= 'Z') c += 32;

            // capitalizar si toca
            if (Mayus && c >= 'a' && c <= 'z') c -= 32;

            Mayus = false;
        }

        fout.put(c);
        size++;
    }
print_space(fout, size, LINE_WIDTH / COLUMNS);
}

void read_print_speciality(std::ofstream& fout, std::ifstream& fin)
{
    int size = 0;
    char c;
    fin >> std::ws;
    while (true)
    {
        fin.get(c);
        if (c == ' ')break;
        if (c >= 'a' && c <= 'z') c -= 32;
        fout.put(c);
        size++;
    }
    print_space(fout, size, LINE_WIDTH / COLUMNS);
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void print_title(std::ofstream& fout, const char* title, const char* subtitle)
{
    fout << std::setw((LINE_WIDTH + TITLE_LENGTH) / 2) << title << std::endl;
    print_line(fout, LINE_WIDTH, '=');
    fout << std::setw((LINE_WIDTH + SUBTITLE_LENGTH) / 2) << subtitle << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_headers(std::ofstream& fout)
{
    fout << std::left << std::setw(LINE_WIDTH / COLUMNS) << "FECHA"
        << std::setw(LINE_WIDTH / COLUMNS) << "PACIENTE"
        << std::setw(LINE_WIDTH / COLUMNS) << "INICIO"
        << std::setw(LINE_WIDTH / COLUMNS) << "FIN"
        << std::setw(LINE_WIDTH / COLUMNS) << "DURACION"
        << std::setw(LINE_WIDTH / COLUMNS) << "% POR SEGURO"
        << std::setw(LINE_WIDTH / COLUMNS) << "MEDICO"
        << std::setw(LINE_WIDTH / COLUMNS) << "ESPECIALIDAD"
        << std::setw(LINE_WIDTH / COLUMNS) << "Pago (cita+medicinas)" << std::endl;
    print_line(fout, LINE_WIDTH, '-');
}

void read_file_doctors(std::ifstream& fin, int& dni, double& discount, int& admission_time, int& discharge_time,
                       int& care_time,
                       int& code_doctor, char& medications, double& price_medicament)
{
    // 94683380   2.60   11:17:52   12:48:30   40414   S   317.86
    fin >> dni >> discount;
    admission_time = read_time(fin);
    discharge_time = read_time(fin);
    if (discharge_time < admission_time) care_time = 24 * 3600 + discharge_time - admission_time;
    care_time = discharge_time - admission_time;
    fin >> code_doctor >> medications;
    if (medications == 'S') fin >> price_medicament;
    fin.ignore(20, '\n');
}

void print_data(std::ofstream& fout, int dni, double discount, int admission_time, int discharge_time, int care_time,
                int date)
{
    print_date(fout, date);
    fout << std::left << std::setw(LINE_WIDTH / COLUMNS) << dni;
    print_time(fout, admission_time);
    print_time(fout, discharge_time);
    print_time(fout, care_time);
    fout << std::fixed << std::setprecision(2) << discount << std::setw(LINE_WIDTH / COLUMNS - 5) << '%';
}

void get_print_data(std::ofstream& fout, std::ifstream& fin, double& total_payment,
                    double discount, int care_time, int code_doctor)
{
    int code;
    double rate_doctor;
    fin.clear();
    fin.seekg(0, std::ios::beg);
    while (true)
    {
        //50611   EDGAR_MUNOZ_VERGEL   Urologia   337.03
        fin >> code;
        if (fin.eof())break;
        if (code != code_doctor)
        {
            fin.ignore(80, '\n');
            continue;
        }
        read_print_name_doctor(fout, fin);
        read_print_speciality(fout, fin);
        fout << std::endl;
        fin >> rate_doctor;
        //total_payment= (care_time*rate_doctor*discount)/3600.0,;
    }
}

void read_print_information(std::ofstream& fout,
                            std::ifstream& input_doctor,
                            std::ifstream& input_appointments,
                            int date)
{
    // 94683380   2.60   11:17:52   12:48:30   40414   S   317.86
    int dni, code_doctor, admission_time, discharge_time, care_time;
    char medications;
    double discount, price_medicament = 0, total_payment = 0;

    read_file_doctors(input_appointments, dni, discount, admission_time, discharge_time, care_time,
                      code_doctor, medications, price_medicament);
    print_data(fout, dni, discount, admission_time, discharge_time, care_time, date);
    get_print_data(fout, input_doctor, total_payment, discount, care_time, code_doctor);
}

void print_appointment_record(std::ofstream& output,
                              std::ifstream& input_doctor_file,
                              std::ifstream& input_appointments_file)
{
    int date;
    char c;
    while (true)
    {
        date = read_date(input_appointments_file);
        if (input_appointments_file.eof()) break;
        input_appointments_file.get(c);
        read_print_information(output, input_doctor_file, input_appointments_file, date);
       // if (true) break;
    }
}

void print_report(const char* output_file_path, const char* input_doctor_file_path,
                  const char* input_appointments_file_path)
{
    std::ofstream output_file;
    std::ifstream input_doctor_file, input_appointments_file;
    open_output_file(output_file, output_file_path);
    open_input_file(input_doctor_file, input_doctor_file_path);
    open_input_file(input_appointments_file, input_appointments_file_path);
    print_title(output_file, "EMPRESA DE SALUD S. A.", "REGISTRO DE CITAS MEDICAS");
    print_headers(output_file);
    print_appointment_record(output_file,
                             input_doctor_file,
                             input_appointments_file);

    output_file.close();
    input_doctor_file.close();
    input_appointments_file.close();
}
