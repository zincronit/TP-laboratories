#include "Functions.hpp"

#include <limits>

void open_input_file(std::ifstream& fin, const char* input_file_path) // file = file input
{
    fin.open(input_file_path, std::ios::in);
    if (not fin.is_open())
    {
        std::cout << "Error: could not open input file " << input_file_path << std::endl;
        std::exit(1);
    }
}

void open_output_file(std::ofstream& fout, const char* output_file_path) // fout = file output
{
    fout.open(output_file_path, std::ios::out);
    if (not fout.is_open())
    {
        std::cout << "Error: could not open output file " << output_file_path << std::endl;
        std::exit(1);
    }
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
    fout << std::right << std::setfill('0') << std::setw(2) << date % 100 << "/" << std::setw(2)
        << (date % 10000) / 100 << "/" << date / 10000 << std::setfill(' ') << std::left;
}

int read_time(std::ifstream& fin)
{
    int hh, mm, ss;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

void print_time(std::ofstream& fout, int time)
{
    fout << std::right << std::setfill('0') << std::setw(2) << time / 3600 << ":" << std::setw(2)
        << (time % 3600) / 60 << ":" << std::setw(2) << time % 60 << std::setfill(' ') << std::left;
}

void print_spaces(std::ofstream& fout, int extra_length, int width)
{
    for (int i = 0; i < width - extra_length; i++) fout.put(' ');
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

bool is_valid_date(int date, int start_date, int end_date)
{
    return date >= start_date && date <= end_date;
}

int read_id(std::ifstream& fin)
{
    int id, id2, id3;
    char c;
    fin >> id >> c >> id2 >> c >> id3;
    return id * 1000000 + id2 * 10000 + id3;
}

void read_print_name(std::ifstream& fin, std::ofstream& fout, int& length_name)
{
    char c;
    fin >> std::ws;
    length_name = 0;
    while (true)
    {
        fin.get(c);
        if (c == ' ') break;
        if (c >= 'a' and c <= 'z') c = c - 32;
        if (c == '_') c = ' ';
        fout.put(c);
        length_name++;
    }
}

void print_locsl_statistics(std::ofstream& fout, int hypertension_count, int normal_pressure_count,
                            int total_care_duration, double total_cost, int total_patiens, int id_mean_pressure,
                            double max_mean_pressure)
{
    fout << std::setw(6) << "RESUMEN DEL CANAL: " << std::endl;
    fout << std::setw(6) << "CANTIDDAD DE ATENCIONES: " << total_patiens << std::endl;
    fout << std::setw(6) << "CANTIDAD DE PACIENTES CON NIVEL DE LA PRESION ARTERIAL NORMAL: " << normal_pressure_count
        << std::endl;
    fout << std::setw(6) << "CANTIDAD DE PACIENTES CON NUVEL DE LA PRESION ARTERIAL EN HIPERTENSION NIVEL 2" <<
        hypertension_count << std::endl;
    fout << std::setw(6) << "PACIENTE CON MAYOR PRESINON ARTERIAL MEDIA: " << id_mean_pressure / 1000000 << '-'
        << (id_mean_pressure % 1000000) / 10000 << '-' << id_mean_pressure % 10000
        << " CON " << max_mean_pressure << std::endl;
    fout << std::setw(6) << "TIEMPO TOTAL DESTINADO A LAS ATENCIONES:   ";
    print_time(fout, total_care_duration);
    fout << std::endl;
    fout << std::setw(6) << "COSTO TOTAL POR LAS ATENCIONES: " << std::fixed
        << std::setprecision(2) << total_cost << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}


void classify_blood_pressure(std::ofstream& fout, int systolic_pressure, int diastolic_pressure
                             , int& normal_pressure_count, int& hypertension_count)
{
    if (systolic_pressure < 120 and diastolic_pressure < 80)
    {
        fout << " (Normal)";
        normal_pressure_count++;
    }
    else if ((systolic_pressure < 120 and diastolic_pressure > 80) or
        (systolic_pressure > 120 and systolic_pressure < 129 and diastolic_pressure < 80))
        fout << " (Elevada)";
    else if ((systolic_pressure > 130 and systolic_pressure < 139) or
        (diastolic_pressure > 80 and diastolic_pressure < 89))
        fout << " (Hiper N1)";
    else if (systolic_pressure >= 140 or diastolic_pressure >= 90)
    {
        fout << " (Hiper N2)";
        hypertension_count++;
    }
}

void print_patient_data(std::ofstream& fout, int admission_time, int discharge_time, double temperature,
                        int systolic_pressure, int diastolic_pressure, int& normal_pressure_count,
                        int& hypertension_count, int& total_care_duration, int& total_cost, int id,
                        int& id_mean_pressure, double& max_mean_pressure)
{
    int care_duration = discharge_time - admission_time;
    double price = 575 * care_duration / 3600.0, mean_pressure = (systolic_pressure * diastolic_pressure) / 3.0;
    print_time(fout, admission_time);
    print_spaces(fout, TIME_LENGTH, LINE_WIDTH / COLUMNS);
    print_time(fout, discharge_time);
    print_spaces(fout,TIME_LENGTH, LINE_WIDTH / COLUMNS);
    print_time(fout, care_duration);
    print_spaces(fout, TIME_LENGTH,LINE_WIDTH / COLUMNS);
    fout << std::left << std::fixed << std::setprecision(2) << std::setw(LINE_WIDTH / COLUMNS) << price
        << std::setprecision(1) << std::setw(LINE_WIDTH / COLUMNS) << temperature
        << std::setprecision(2) << std::setw(LINE_WIDTH / COLUMNS) << mean_pressure
        << systolic_pressure << '/' << diastolic_pressure;
    classify_blood_pressure(fout, systolic_pressure, diastolic_pressure
                            , normal_pressure_count, hypertension_count);
    total_care_duration += care_duration;
    total_cost += price;
    if (max_mean_pressure < mean_pressure)
    {
        max_mean_pressure = mean_pressure;
        id_mean_pressure = id;
    }
}

void print_body(std::ifstream& fin, std::ofstream& fout)
{
    int id, length_name, admission_time, discharge_time, systolic_pressure, diastolic_pressure, id_mean_pressure;
    int normal_pressure_count = 0, hypertension_count = 0, total_care_duration = 0, total_patiens = 0, total_cost = 0;
    double temperature, max_mean_pressure = 0.0;
    char c;
    while (true)
    {
        //766-20-3662    N_Sparsholt    01:13:00    39.5    104    61    01:50:47
        id = read_id(fin);
        fout << std::left << id;
        print_spaces(fout,ID_LENGTH, LINE_WIDTH / COLUMNS);
        read_print_name(fin, fout, length_name);
        print_spaces(fout, length_name,LINE_WIDTH / COLUMNS);
        admission_time = read_time(fin);
        fin >> temperature >> systolic_pressure >> diastolic_pressure;
        discharge_time = read_time(fin);
        print_patient_data(fout, admission_time, discharge_time, temperature, systolic_pressure, diastolic_pressure,
                           normal_pressure_count, hypertension_count, total_care_duration, total_cost, id,
                           id_mean_pressure, max_mean_pressure);
        fout << std::endl;
        total_patiens++;
        fin.get(c);
        if (c == '\n')break;
    }
    print_line(fout, LINE_WIDTH, '-');
    print_locsl_statistics(fout, hypertension_count, normal_pressure_count, total_care_duration, total_cost,
                           total_patiens,
                           id_mean_pressure, max_mean_pressure);
}

void print_header(std::ofstream& fout, int date)
{
    fout << "FECHA:   ";
    print_date(fout, date);
    fout << std::endl;
    fout << "REGISTRO DE ATENCIONES:" << std::endl;
    print_line(fout, LINE_WIDTH, '-');
    fout << std::endl;
    fout << std::left << std::setw(LINE_WIDTH / 9) << "ID" << std::setw(LINE_WIDTH / COLUMNS) << "NOMBRE"
        << std::setw(LINE_WIDTH / COLUMNS) << "INGRESO" << std::setw(LINE_WIDTH / COLUMNS) << "ALTA"
        << std::setw(LINE_WIDTH / COLUMNS) << "ATENCION" << std::setw(LINE_WIDTH / COLUMNS) << "ATENCION"
        << std::setw(LINE_WIDTH / COLUMNS) << "TEMPERATURA" << std::setw(LINE_WIDTH / COLUMNS) << "MEDIA"
        << std::setw(LINE_WIDTH / COLUMNS) << "PRESION ARTERIAL" << std::right << std::endl;
}

void print_medical_report(std::ifstream& fin, std::ofstream& fout, int start_date, int end_date)
{
    int date;
    while (true)
    {
        date = read_date(fin);
        if (fin.eof()) break;
        if (not is_valid_date(date, start_date, end_date))
        {
            fin.ignore(1200, '\n');
            continue;
        }
        print_header(fout, date);
        print_body(fin, fout);
        //print_locsl_statistics();
    }
    //print_global_statistics();
}

void print_title(std::ofstream& fout, const char* title, const char* subtitle, const char* subtitle2, int start_date,
                 int end_date)
{
    fout << std::setw((LINE_WIDTH + TITLE_LENGTH) / 2) << title << std::endl;
    fout << std::setw((LINE_WIDTH + SUBTITLE_LENGTH) / 2) << subtitle << std::endl;
    fout << std::setw(LINE_WIDTH / 2) << subtitle2;
    print_date(fout, start_date);
    fout << " Y EL ";
    print_date(fout, end_date);
    fout << std::endl;
    print_line(fout,LINE_WIDTH, '=');
}

void print_report(const char* input_file_path, const char* output_file_path, int start_date, int end_date)
{
    std::ifstream input_file;
    std::ofstream output_file;
    open_input_file(input_file, input_file_path);
    open_output_file(output_file, output_file_path);
    print_title(output_file, "CLINICA DE URGENCIAD TP_SALUD", "REGISTRO DE LAS ATENCIONES"
                , "ATENCIONES REALIZADAS ENTRE EL ", start_date, end_date);
    print_medical_report(input_file, output_file, start_date, end_date);

    input_file.close();
    output_file.close();
}
