#include "Functions.hpp"

void open_output_file(std::ofstream &fout, const char *file_path) {
    fout.open(file_path, std::ios::out);
    if (not fout.is_open()) {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream &fin, const char *file_path) {
    fin.open(file_path, std::ios::in);
    if (not fin.is_open()) {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}

void print_line(std::ofstream &fout, int width, char c) {
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void print_spaces(std::ofstream &fout, int extra, int width) {
    for (int i = 0; i < width - extra; i++) fout.put(' ');
}

void print_text(std::ofstream &fout, const char *text, int width) {
    fout << std::left << std::setw(width) << text;
}

char *read_string(std::ifstream &fin, char delimiter) {
    char buffer[TEXT_LENGTH];
    char *string = nullptr;
    fin.getline(buffer, TEXT_LENGTH, delimiter);
    if (fin.eof()) return string;
    string = new char[std::strlen(buffer) + 1];
    std::strcpy(string, buffer);
    return string;
}

char *copy_string(char *buffer) {
    char *string = new char[std::strlen(buffer) + 1];
    std::strcpy(string, buffer);
    return string;
}

Hora read_time(std::ifstream &fin, bool read_character) {
    Hora t;
    char c;
    fin >> t.horas >> c >> t.minutos >> c >> t.segundos;
    if (read_character) fin.ignore();
    t.segundos_HHHHMMSS = t.horas * 3600 + t.minutos * 60 + t.segundos;
    return t;
}

void print_time(std::ofstream &fout, Hora t, int width) {
    t.horas = t.segundos_HHHHMMSS / 3600;
    t.minutos = t.segundos_HHHHMMSS % 3600 / 60;
    t.segundos = t.segundos_HHHHMMSS % 60;
    fout << std::right << std::setfill('0') << std::setw(2) << t.horas << ':'
            << std::setw(2) << t.minutos << ':'
            << std::setw(2) << t.segundos << std::left << std::setfill(' ');
    print_spaces(fout, 8, width);
}

Fecha read_date(std::ifstream &fin, bool read_character) {
    Fecha d;
    char c;
    fin >> d.dia >> c >> d.mes >> c >> d.ano;
    if (read_character) fin.ignore();
    d.fecha_AAAAMMDD = d.ano * 10000 + d.mes * 100 + d.dia;
    return d;
}

void print_date(std::ofstream &fout, Fecha d, int width) {
    fout << std::right << std::setfill('0') << std::setw(2) << d.dia << '/'
            << std::setw(2) << d.mes << '/'
            << std::setw(4) << d.ano << std::left << std::setfill(' ');
    print_spaces(fout, 10, width);
}

int read_int(std::ifstream &fin, bool read_character) {
    int value;
    fin >> value;
    if (read_character) fin.ignore();
    return value;
}

double read_double(std::ifstream &fin, bool read_character) {
    double value;
    fin >> value;
    if (read_character) fin.ignore();
    return value;
}

Codigo read_code(std::ifstream &fin, bool read_character) {
    Codigo k;
    char c;
    fin >> k.valor1 >> c >> k.valor2 >> c >> k.valor3;
    if (read_character) fin.ignore();
    return k;
}

void read_data_doctors_file(const char *file_path,
                            Medico *&d,
                            int &count) {
    std::ifstream fin;
    open_input_file(fin, file_path);
    d = new Medico[MAX_DOCTORS]{};
    int doctor_code = 0;
    while (true) {
        // 7727,CABRERA CANALES GUILLERMO EDRIC,159.62,Gastroenterologia
        doctor_code = read_int(fin, true);
        if (fin.eof()) break;
        d[count].nombre = read_string(fin, ',');
        d[count].tarifa = read_double(fin, true);
        d[count].especialidad = read_string(fin, '\n');
        d[count].codigo = doctor_code;
        count++;
    }
    fin.close();
}

void print_data_doctors_file(const char *file_path,
                             Medico *d,
                             int count) {
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "DATA DOCTORS" << std::endl;
    print_line(fout, 110, '=');
    int width = 110 / 4;
    print_text(fout, "DOCTOR CODE", width);
    print_text(fout, "DOCTOR NAMR", width);
    print_text(fout, "DOCTOR SPECIALTY", width);
    print_text(fout, "DOCTOR RATE", width);
    fout << std::endl;
    print_line(fout, 110, '-');
    fout << std::fixed << std::setprecision(2);
    for (int i = 0; i < count; i++) {
        fout << std::setw(width-10) << d[i].codigo;
        print_text(fout, d[i].nombre, width+10);
        print_text(fout, d[i].especialidad, width);
        fout << d[i].tarifa << std::endl;
    }

    fout.close();
}

void swap_struct_doctors(Medico &a, Medico &b) {
    Medico temp;
    temp = a;
    a = b;
    b = temp;
}

void sort_doctors(Medico *d, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (std::strcmp(d[i].especialidad, d[j].especialidad) > 0 or
                (std::strcmp(d[i].especialidad, d[j].especialidad) == 0 and
                 std::strcmp(d[i].nombre, d[j].nombre) < 0)) {
                swap_struct_doctors(d[i], d[j]);
            }
        }
    }
}


void read_data_attentions_file(const char *file_path,
                               Atencion *&a,
                               int &count) {
    std::ifstream fin;
    open_input_file(fin, file_path);
    a = new Atencion[MAX_ATTENTIONS]{};
    char c;
    Fecha d;
    Hora admisiion_time{}, discharge_time{};
    while (true) {
        // 1/04/2023,01:21:00,691-12-9990,03:13:54,4393,
        d = read_date(fin, true);
        if (fin.eof()) break;
        while (true) {
            // 01:21:00,691-12-9990,03:13:54,4393,
            admisiion_time = read_time(fin, true);
            a[count].paciente = read_code(fin, true);
            discharge_time = read_time(fin, true);
            a[count].duracion.segundos_HHHHMMSS = discharge_time.segundos_HHHHMMSS - admisiion_time.segundos_HHHHMMSS;
            if (admisiion_time.segundos_HHHHMMSS > discharge_time.segundos_HHHHMMSS) {
                a[count].duracion.segundos_HHHHMMSS =
                        24 * 3600 - admisiion_time.segundos_HHHHMMSS + discharge_time.segundos_HHHHMMSS;
            }
            a[count].codigoMedico = read_int(fin, false);
            a[count].fecha = d;
            count++;
            fin.get(c);
            if (c == '\n' or fin.eof()) break;
        }
    }
    fin.close();
}

void print_code(std::ofstream &fout, Codigo c, int width) {
    fout << c.valor1 << '-' << c.valor2 << '-' << c.valor3;
    print_spaces(fout, 11, width);
}

void print_data_attentions(const char *file_path,
                           Atencion *a,
                           int count) {
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "DATA ATTENTIONS" << std::endl;
    print_line(fout, 100, '=');
    int width = 100 / 4;
    print_text(fout, "DATE", width);
    print_text(fout, "DOCTOR CODE", width);
    print_text(fout, "DURATION", width);
    print_text(fout, "PATIENT CODE", width);
    fout << std::endl;
    print_line(fout, 100, '-');
    for (int i = 0; i < count; i++) {
        print_date(fout, a[i].fecha, width);
        fout << std::setw(width) << a[i].codigoMedico;
        print_time(fout, a[i].duracion, width);
        print_code(fout, a[i].paciente, width);
        fout << std::endl;
    }
    fout.close();
}

void to_lower_case(char* name) {
    for (int i = 0; i < strlen(name); i++) {
        if (name[i] >= 'A' && name[i] <= 'Z') name[i] += 32;
    }
}

void camel_case(char* name) {
    bool flag = true;
    to_lower_case(name);
    for (int i = 0; i < strlen(name); i++) {
        if (flag) {
            name[i] -=32;
            flag = false;
        }
        if (name[i] == ' ') flag = true;
    }
}


void print_static_part(std::ofstream &fout, Medico &d, int width, int i) {
    camel_case(d.nombre);
    fout << i + 1 << ")  Medico:" << std::endl;
    fout << "CODIGO: " << d.codigo << std::endl;
    fout << "NONBRE: " << d.nombre << std::endl;
    fout << "TARFIFA: " << d.tarifa << std::endl;
    fout << "ESPECIALIDAD: " << d.especialidad << std::endl;
    print_line(fout, LINE_WIDTH, '=');
    fout << "ATENCIONES HECHAS: " << std::endl;
    print_text(fout, "No. FECHA", width);
    print_text(fout, "CODIGO DEL PACIENTE", width);
    print_text(fout, "DURACION", width);
    print_text(fout, "PAGOE", width);
    fout << std::endl;
}

void print_dynamic_part(std::ofstream &fout,
                        Medico &d,
                        Atencion *a,
                        int count,
                        int width,
                        int &total_attentions,
                        double &total_payment,
                        Hora &h) {
    int j = 0;
    for (int i = 0; i < count; i++) {
        if (d.codigo == a[i].codigoMedico) {
            fout << std::right << std::setfill('0') << std::setw(2) << j+1 << ") "
                    << std::left << std::setfill(' ');
            print_date(fout, a[i].fecha, width);
            print_code(fout, a[i].paciente, width-4);
            print_time(fout, a[i].duracion, width);
            int payment = d.tarifa * a[i].duracion.segundos_HHHHMMSS / 3600.0;
            fout << payment << std::endl;
            total_attentions++;
            total_payment += payment;
            if (h.segundos_HHHHMMSS < a[i].duracion.segundos_HHHHMMSS) {
                h.segundos_HHHHMMSS = a[i].duracion.segundos_HHHHMMSS;
            }
            j++;
        }
    }
}

void print_statistics(std::ofstream &fout,
                      int total_attentions,
                      double total_payment,
                      Hora h) {
    print_line(fout, LINE_WIDTH, '=');
    fout << "NUMERO TOTAL DE ATENCIONES: " << total_attentions << std::endl;
    fout << "TOTAL DE INGRESOS: " << total_payment << std::endl;
    fout << "ATENCIÓN CON MAYOR DURACION: ";
    print_time(fout, h, 50);
    fout << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_report(const char *file_path,
                  Medico *d,
                  int doctors_count,
                  Atencion *a,
                  int attentions_count) {
    std::ofstream fout;
    int width = LINE_WIDTH / COLUMNS;
    open_output_file(fout, file_path);
    fout << std::fixed << std::setprecision(2);
    for (int i = 0; i < doctors_count; i++) {
        int total_attentions = 0;
        double total_payment = 0.0;
        Hora h{};
        print_static_part(fout, d[i], width, i);
        print_dynamic_part(fout,
                           d[i],
                           a,
                           attentions_count,
                           width,
                           total_attentions,
                           total_payment,
                           h);
        print_statistics(fout,
                         total_attentions,
                         total_payment,
                         h);
    }
    fout.close();
}
