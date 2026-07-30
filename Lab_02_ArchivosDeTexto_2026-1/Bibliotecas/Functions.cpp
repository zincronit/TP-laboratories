#include "Functions.hpp"

#include <limits>
#include <set>

void open_output_file(std::ofstream &output_file, const char *file_path) {
    output_file.open(file_path, std::ios::out);
    if (not output_file.is_open()) {
        std::cout << "Error opening file " << file_path << std::endl;
    }
}

void open_input_file(std::ifstream &input_file, const char *file_path) {
    input_file.open(file_path, std::ios::in);
    if (not input_file.is_open()) {
        std::cout << "Error opening file " << file_path << std::endl;
    }
}

int read_date(std::ifstream &fin) {
    // file input
    int dd, mm, yy;
    char c;
    fin >> dd >> c >> mm >> c >> yy;
    return yy * 10000 + mm * 100 + dd;
}

void print_date(std::ofstream &fout, int date) {
    // fout = file output
    fout << std::right << std::setfill('0') << std::setw(2) << date % 100 << '/'
            << std::setw(2) << (date % 10000) / 100 << '/' << date / 10000 << std::left << std::setfill(' ');
}

int read_time(std::ifstream &fin) {
    int hh, mm, yy;
    char c;
    fin >> hh >> c >> mm >> c >> yy;
    return hh * 3600 + mm * 60 + yy;
}

void print_time(std::ofstream &fout, int time) {
    fout << std::right << std::setfill('0') << std::setw(2) << time / 3600 << ':'
            << std::setw(2) << (time % 3600) / 60 << ':' << std::setw(2) << time % 60
            << std::left << std::setfill(' ');
}

int read_id(std::ifstream &fin) {
    int id, id2, id3;
    char c;
    fin >> id >> c >> id2 >> c >> id3;
    return id * 1000000 + id2 * 1000 + id3;
}

void print_line(std::ofstream &fout, int width, char c) {
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

bool is_valid_day(int date, int start_date, int end_date) {
    return date >= start_date && date <= end_date;
}

void read_print_name(std::ofstream &fout, std::ifstream &fin, int &length_name) {
    length_name = 0;
    fin >> std::ws;
    char c;
    while (true) {
        fin.get(c);
        if (c == ' ') break;
        if (c >= 'a' and c <= 'z') c = c - 32;
        if (c == '_') c = ' ';
        fout.put(c);
        length_name++;
    }
}

void print_spaces(std::ofstream &fout, int extra_length, int width) {
    for (int i = 0; i < width - extra_length; i++) fout.put(' ');
}

void print_statistic(std::ofstream &fout, int total_patiens, int total_care_time, double total_cost) {
    fout << std::setw(6) << "RESUMEN DE LA FECHA: " << std::endl;
    fout << std::setw(6) << "CATIDAD DE ATENCIONES:   " << total_patiens << std::endl;
    fout << std::setw(6) << "CANTIDAD DE PACIENTES MENORES DE EDAD QUE PRESENTAN FIEBRE: " << std::endl;
    fout << std::setw(6) << "TIEMPO TOTAL DESTINADO A ATENCIONES: ";
    print_time(fout, total_care_time);
    fout << std::endl;
    fout << std::setw(6) << "COSTO TOTAL POR LAS ATENCIONES: " << std::setprecision(2) << total_cost << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void type_pressure(std::ofstream &fout, int systolic_pressure, int diastolic_pressure) {
    if (systolic_pressure < 120 and diastolic_pressure < 80) fout << " (Normal)";
    else if ((systolic_pressure < 120 and diastolic_pressure > 80)
             or (systolic_pressure > 120 and systolic_pressure < 129 and diastolic_pressure < 80))
        fout << " (Elevada)";
    else if ((systolic_pressure > 130 and systolic_pressure < 139)
             or (diastolic_pressure > 80 and diastolic_pressure < 89))
        fout << " (Hiper N1)";
    else if (systolic_pressure >= 140 or diastolic_pressure >= 90) fout << " (Hiper N2)";
}


void print_patien_information(std::ofstream &fout, int age, int admission_time, int discharge_time
                              , int care_time, double temperature, int systolic_pressure, int diastolic_pressure,
                              double cost_attention) {
    fout << std::setw(LINE_WIDTH / COLUMNS) << age;
    print_time(fout, admission_time);
    print_spaces(fout,TIME_LENGTH,LINE_WIDTH / COLUMNS);
    print_time(fout, discharge_time);
    print_spaces(fout,TIME_LENGTH,LINE_WIDTH / COLUMNS);
    print_time(fout, care_time);
    print_spaces(fout,TIME_LENGTH,LINE_WIDTH / COLUMNS);
    fout << std::setw(LINE_WIDTH / COLUMNS) << std::fixed << std::setprecision(2) << cost_attention
            << std::setw(LINE_WIDTH / COLUMNS) << std::setprecision(1) << temperature
            << systolic_pressure << '/' << diastolic_pressure;
    type_pressure(fout, systolic_pressure, diastolic_pressure);
    fout << std::endl;
}


void print_body(std::ofstream &fout, std::ifstream &fin, int &global_attentions, int &global_time,
                double &global_cost) {
    int id, length_name, age, admission_time, discharge_time, care_time
            , systolic_pressure, diastolic_pressure, total_patiens = 0, total_care_time = 0;
    double price_rate, temperature, cost_attention, total_cost = 0.0;
    char c;
    //766-20-3662    N_Sparsholt    01:13:00    69    39.5    104    61    01:50:47    115.706
    while (true) {
        fin.get(c);
        if (c == '\n') break;
        id = read_id(fin);
        fout << std::left << id;
        print_spaces(fout, ID_LENGTH, LINE_WIDTH / COLUMNS);
        read_print_name(fout, fin, length_name);
        print_spaces(fout, length_name,LINE_WIDTH / COLUMNS);
        admission_time = read_time(fin);
        fin >> age >> temperature >> systolic_pressure >> diastolic_pressure;
        discharge_time = read_time(fin);
        fin >> price_rate;
        care_time = discharge_time - admission_time;
        cost_attention = price_rate * care_time / 60.0;
        print_patien_information(fout, age, admission_time, discharge_time, care_time
                                 , temperature, systolic_pressure, diastolic_pressure, cost_attention);
        total_cost += cost_attention;
        total_patiens++;
        total_care_time += care_time;
    }
    print_line(fout, LINE_WIDTH, '-');
    print_statistic(fout, total_patiens, total_care_time, total_cost);
    global_attentions += total_patiens;
    global_time += total_care_time;
    global_cost += total_cost;
}


void print_header(std::ofstream &fout, int date) {
    fout << "FECHA: ";
    print_date(fout, date);
    fout << std::endl;
    fout << "REGISTRO DE ATENCIONES" << std::endl;
    print_line(fout, LINE_WIDTH, '-');
    fout << std::left << std::setw(LINE_WIDTH / COLUMNS) << "ID" << std::setw(LINE_WIDTH / COLUMNS) << "NOMBRE"
            << std::setw(LINE_WIDTH / COLUMNS) << "EDAD" << std::setw(LINE_WIDTH / COLUMNS) << "INGRESO"
            << std::setw(LINE_WIDTH / COLUMNS) << "ALTA" << std::setw(LINE_WIDTH / COLUMNS) << "DURACION"
            << std::setw(LINE_WIDTH / COLUMNS) << "COSTO" << std::setw(LINE_WIDTH / COLUMNS) << "TEMPERATURA"
            << std::setw(LINE_WIDTH / COLUMNS) << "PRESION ARTERIAL" << std::endl;
}


void print_title(std::ofstream &fout, std::ifstream &fin, const char *title, const char *subtitle,
                 const char *subtitle2, int start_date, int end_date) {
    fout << std::setw((TITLE_LENGTH + LINE_WIDTH) / 2) << title << std::endl;
    fout << std::setw((SUBTITLE_LENGTH + LINE_WIDTH) / 2) << subtitle << std::endl;
    fout << std::setw(LINE_WIDTH / 2) << subtitle2;
    print_date(fout, start_date);
    fout << " Y EL ";
    print_date(fout, end_date);
    fout << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_global_statistic(std::ofstream &fout, int global_time, double global_cost, int global_attention) {
    fout << "RESUMEN FINAL: ";
    fout << std::setw(6) << "CANTIDA DE ATENCIONES " << global_attention << std::endl;
    fout << std::setw(6) << "TIEMPO TOTAL";
    print_time(fout, global_time);
    fout << std::endl;
    fout << std::setw(6) << "COSTO TOTAL " << global_cost << std::endl;
}

void print_report(const char *output_file_path, const char *input_file_path, int start_date, int end_date) {
    std::ofstream output_file;
    std::ifstream input_file;
    open_output_file(output_file, output_file_path);
    open_input_file(input_file, input_file_path);
    print_title(output_file, input_file, "CLINICA DE URGENCIAS TP_SALUD"
                , "REGISTRO DE LAS ATENCIONES", "ATENCIONES REALIZADAS ENTRE EL ", start_date, end_date);
    int date, i = 0;
    int global_attentions = 0, global_time;
    double global_cost;
    while (true) {
        date = read_date(input_file);
        if (input_file.eof()) break;
        if (not is_valid_day(date, start_date, end_date)) {
            input_file.ignore(1400, '\n');
            continue;
        }
        print_header(output_file, date);
        print_body(output_file, input_file, global_attentions, global_time, global_cost);
        // if (i == 0) break;
    }
    print_global_statistic(output_file, global_time,  global_cost, global_attentions);

    output_file.close();
    input_file.close();
}
