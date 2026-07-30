#include "Functions.hpp"

void open_output_file(std::ofstream &output, const char *file_path) {
    output.open(file_path);
    if (not output.is_open()) {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream &input, const char *file_path) {
    input.open(file_path);
    if (not input.is_open()) {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}


void print_line(std::ofstream &fout, int width, char c) {
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void ignore_character(std::ifstream &fin, char delimited) {
    char c;
    fin >> std::ws;
    while (fin.get(c) and c != delimited);
}

void print_text(std::ofstream &fout, const char *text, int width) {
    fout << std::left << std::setw(width) << text;
}


void read_data_especiality_file(const char *file_path,
                                int *codes_especialies,
                                double *rate_especialities,
                                int &size_especialities) {
    std::ifstream fin;
    open_input_file(fin, file_path);
    // 576   Pediatria   268.65
    int code;
    while (true) {
        fin >> code;
        if (fin.eof()) break;
        ignore_character(fin, ' ');
        fin >> rate_especialities[size_especialities];
        codes_especialies[size_especialities] = code;
        size_especialities++;
    }
    fin.close();
}

void print_arrays_especialty_file(const char *file_path,
                                  int *codes_especialies,
                                  double *rate_especialities,
                                  int size_especialities) {
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << std::fixed << std::setprecision(2);
    fout << "ARRAYS DEL ARCHIVO ESPICIALIDADES" << std::endl;
    print_line(fout, 50, '=');
    print_text(fout, "CODIGOS", 20);
    print_text(fout, "TARIFA", 20);
    fout << std::endl;
    print_line(fout, 50, '-');
    for (int i = 0; i < size_especialities; i++) {
        fout << std::setw(20) << codes_especialies[i]
                << std::setw(20) << rate_especialities[i];
        fout << std::endl;
    }
    fout.close();
}

void print_arrays_patient_file(const char *file_path,
                               int *codes_patients,
                               char *sex_patients,
                               int *ages_patients,
                               int size_patients) {
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "ARRAYS DEL ARCHIVO PACIENTRES" << std::endl;
    print_line(fout, 60, '=');
    print_text(fout, "CODIGOS", 20);
    print_text(fout, "SEXO", 20);
    print_text(fout, "EDAD", 20);
    fout << std::endl;
    print_line(fout, 50, '-');
    for (int i = 0; i < size_patients; i++) {
        fout << std::setw(20) << codes_patients[i]
                << std::setw(20) << sex_patients[i]
                << std::setw(20) << ages_patients[i];
        fout << std::endl;
    }
    fout.close();
}

int read_code(std::ifstream &fin) {
    int code, code2, code3;
    char c;
    fin >> code;
    if (fin.eof()) return -1;
    fin >> c >> code2 >> c >> code3;
    return code * 1000000 + code2 * 1000 + code3;
}

void read_data_patient_file(const char *file_path,
                            int *codes_patients,
                            char *sex_patients,
                            int *ages_patients,
                            int &size_patients) {
    std::ifstream fin;
    open_input_file(fin, file_path);
    int code;
    //131-71-6388   Terram/Kunzler-A.   M   60
    while (true) {
        code = read_code(fin);
        if (fin.eof()) break;
        ignore_character(fin, ' ');
        fin >> sex_patients[size_patients] >> ages_patients[size_patients];
        codes_patients[size_patients] = code;
        size_patients++;
    }
    fin.close();
}

int read_date(std::ifstream &fin) {
    int dd, mm, yy;
    char c;
    fin >> dd;
    if (fin.eof()) return -1;
    fin >> c >> mm >> c >> yy;
    return yy * 10000 + dd * 100 + mm;
}

int read_time(std::ifstream &fin) {
    int hh, mm, ss;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

int find_index_patient(int *codes_patients, int size, int code_patient) {
    for (int i = 0; i < size; i++) {
        if (code_patient == codes_patients[i]) return i;
    }
    return NOT_FOUNDED;
}

int find_index_especiality(int *codes_especialities, int size, int code_speciality) {
    for (int i = 0; i < size; i++) {
        if (code_speciality == codes_especialities[i]) return i;
    }
    return NOT_FOUNDED;
}

void update_arrays_patients(int index_patient, int index_especiality,
                            int *ages_patients,
                            double *rate_especialities,
                            double *payments_attentions,
                            int care_time) {
    double discount = 0;
    if (ages_patients[index_patient] < 18) discount = 0.05;
    if (ages_patients[index_patient] > 64) discount = 0.18;
    payments_attentions[index_patient] += (care_time / 3600.0) * rate_especialities[index_especiality] * (1 - discount);
}

void join_data(const char *file_path,
               int *codes_especialies,
               double *rate_especialities,
               int size_especialties,
               int *codes_patients,
               int *ages_patients,
               int size_patients,
               int *diastolic_pressures,
               int *systolic_pressures,
               double *temperatures,
               int *hearts_frecuency,
               int *dates_attentions,
               double *payments_attentions) {
    std::ifstream fin;
    open_input_file(fin, file_path);
    int date, code_patient, code_especiality, diastolic_pressure, oxigen, care_time;
    int index_patient, index_especiality, heart_frecuency, systolic_pressure;
    double temperature;
    while (true) {
        ///29/04/2023    236-99-6309    52    125    76    38.3    89    369    02:40:57
        date = read_date(fin);
        if (fin.eof()) break;
        code_patient = read_code(fin);
        fin >> heart_frecuency >> systolic_pressure >> diastolic_pressure >> temperature >> oxigen >> code_especiality;
        care_time = read_time(fin);
        index_especiality = find_index_especiality(codes_especialies, size_especialties, code_especiality);
        index_patient = find_index_patient(codes_patients, size_patients, code_patient);
        if (index_patient != NOT_FOUNDED and index_especiality != NOT_FOUNDED) {
            update_arrays_patients(index_patient, index_especiality,
                                   ages_patients,
                                   rate_especialities,
                                   payments_attentions,
                                   care_time);

            if (temperature > temperatures[index_patient]) {
                temperatures[index_patient] = temperature;
                diastolic_pressures[index_patient] = diastolic_pressure;
                systolic_pressures[index_patient] = systolic_pressure;
                hearts_frecuency[index_patient] = heart_frecuency;
                dates_attentions[index_patient] = date;
            }
        } else std::cout << "Not founded  " << code_patient << "   Not founded  " << code_especiality << std::endl;
    }
    fin.close();
}


void print_title(std::ofstream &fout) {
    fout << std::right << std::setw((LINE_WIDTH + 30) / 2) << "CLINICA DE URGENCIAS TP_SALUD" << std::endl;
    fout << std::setw((LINE_WIDTH + 48) / 2) << "REGISTRO DE ATENCIONES CRITICAS DE LOS PACIENTES" << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_headers(std::ofstream &fout) {
    int width = LINE_WIDTH / COLUMNS;
    fout << "No.  ";
    print_text(fout, "CODIGO", width);
    print_text(fout, "SEXO", width);
    print_text(fout, "EDAD", width);
    print_text(fout, "TEMPERATURA MAXIMA", width);
    print_text(fout, "PRESS. SISTOLICA", width);
    print_text(fout, "PRESS. DIASTOLICA", width);
    print_text(fout, "FRECUENCIA CARDIACA", width);
    print_text(fout, "FECHA", width);
    print_text(fout, "GASTO EN ATENCIONES", width);
    fout << std::endl;
}
void print_date(std::ofstream &fout,int date, int width) {
    fout << std::right << std::setfill('0')<< std::setw(2) << date%100 << '/'
    << std::setw(2) << (date%10000)/100 << '/' << date/10000 << std::left << std::setfill(' ');
    for (int i=0 ;i < width -10 ; i++) fout.put(' ');
}

void print_report(const char *file_path,
                  int *codes_patients,
                  char *sex_patients,
                  int *ages_patients,
                  int size_patients,
                  int *diastolic_pressures,
                  int *systolic_pressures,
                  double *temperatures,
                  int *hearts_frecuency,
                  int *dates_attentions,
                  double *payments_attentions) {
    std::ofstream fout;
    open_output_file(fout, file_path);
    print_title(fout);
    print_headers(fout);
    int width = LINE_WIDTH / COLUMNS;
    fout << std::fixed << std::setprecision(2);
    double prom_ages=0, prom_systolic_pressures=0, prom_diastolic_pressures=0,
    prom_temperatures=0, prom_frecuency, total_revenue=0;
    for (int i = 0; i < size_patients; i++) {
        prom_ages += ages_patients[i];
        prom_systolic_pressures += systolic_pressures[i];
        prom_diastolic_pressures += diastolic_pressures[i];
        prom_temperatures += temperatures[i];
        prom_frecuency += hearts_frecuency[i];
        total_revenue += payments_attentions[i];
        fout << std::right << std::setw(2) << std::setfill('0') << i+1 <<")   "
        << std::setfill(' ') << std::left<<std::setw(width)  << codes_patients[i]
        <<std::setw(width) << sex_patients[i]<< std::setw(width)
        << ages_patients[i]<< std::setw(width) << temperatures[i]
        <<std::setw(width) << systolic_pressures[i]<< std::setw(width) << diastolic_pressures[i]
        << std::setw(width) << hearts_frecuency[i];
        print_date(fout, dates_attentions[i], width);
       fout  << payments_attentions[i]<< std::endl;
    }
    print_line(fout ,LINE_WIDTH,'=');
    // print_prom(prom_ages, prom_systolic_pressures, prom_diastolic_pressures,
  // prom_temperatures, prom_frecuency, total_revenue )
}
