#include "Functions.hpp"

void open_output_file(std::ofstream& output_file, const char* file_path)
{
    output_file.open(file_path, std::ios::out);
    if (not output_file.is_open())
    {
        std::cout << "Could not open file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& input_file, const char* file_path)
{
    input_file.open(file_path, std::ios::in);
    if (not input_file.is_open())
    {
        std::cout << "Could not open file " << file_path << std::endl;
        std::exit(1);
    }
}

void print_spaces(std::ofstream& fout, int extra_length, int width)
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

int read_time(std::ifstream& fin)
{
    int hh, mm, ss;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

int read_time_minute(std::ifstream& fin)
{
    int mm, ss;
    char c;
    fin >> mm >> c >> ss;
    return mm * 60 + ss;
}
void print_time_minute(std::ofstream& fout, int time)
{
    fout << std::right << std::setfill('0') << std::setw(2) << time/60 <<':' <<std::setw(2) << time%60
    << std::left << std::setfill(' ');
}
void print_time(std::ofstream& fout, int time)
{
    fout <<std::right << std::setfill('0') << std::setw(2) << time/3600 << ':' << std::setw(2)
    << (time%3600)/60 << ':' << std::setw(2) << time %60 <<std::left << std::setfill(' ');
}

void print_date(std::ofstream& fout, int date, int date_length, int width)
{
    fout << std::right << std::setfill('0') << std::setw(2) << date % 100 << "/" << std::setw(2)
        << (date % 10000) / 100 << "/" << date / 10000 << std::left << std::setfill(' ');
    print_spaces(fout, date_length, width);
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; ++i) fout.put(c);
    fout << std::endl;
}

void read_print_name(std::ofstream& fout, std::ifstream& fin, int& length_name)
{
    fin >> std::ws;
    length_name = 0;
    char c;
    while (true)
    {
        fin.get(c);
        if (c == ' ') break;
        if (c >= 'a' and c <= 'z') c = c - 32;
        fout.put(c);
        length_name++;
    }
}


void print_header(std::ofstream& fout,
                  std::ifstream& fin,
                  int& number_channel,
                  char& code_char,
                  int& code_int,
                  double& rating,
                  int date)
{
    //06/01/2022      G2281      Gaules      3.93      501133-867160-614102-647182-570116-683126-323171
    int length_name;
    fin >> code_char >> code_int;
    fout << "CANAL No. " << number_channel << std::endl;
    number_channel++;
    fout << std::left << std::setw(6) << "" << std::setw((LINE_WIDTH - 6) / COLUMNS) << "NOMBRE"
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << "CODIGO" << std::setw((LINE_WIDTH - 6) / COLUMNS) << "CREADO EL"
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << "RATING DE CALIDAD" << std::endl;
    fout << std::left << std::setw(6) << "";
    read_print_name(fout, fin, length_name);
    print_spaces(fout, length_name, (LINE_WIDTH - 6) / COLUMNS);
    fout << code_char << code_int;
    print_spaces(fout, CODE_LENGTH, (LINE_WIDTH - 6) / COLUMNS);
    print_date(fout, date,DATE_LENGTH, (LINE_WIDTH - 6) / COLUMNS);
    fin >> rating;
    fout << std::fixed << std::setprecision(2) << rating << std::endl;
    print_line(fout, LINE_WIDTH, '-');
    fout << "ETIQUETAS REPRODUCIDAS " << std::endl;
    fout << std::setw(3) << "" << "No. " << std::setw((LINE_WIDTH - 5) / COLUMNS2) << "FECHA"
        << std::setw((LINE_WIDTH - 5) / COLUMNS2) << "ETIQUETA"
        << std::setw((LINE_WIDTH - 5) / COLUMNS2) << "DESCRIPCION"
        << std::setw((LINE_WIDTH - 5) / COLUMNS2) << "DURACION"
        << std::setw((LINE_WIDTH - 5) / COLUMNS2) << " CANTIDAD DE REPRODUCCIONES"
        << std::setw((LINE_WIDTH - 5) / COLUMNS2) << "TIEMPO TOTAL REPRODUCIDO" << std::endl;
}


void print_search_info_label(std::ofstream& fout,
                             std::ifstream& fin,
                             int label_code,
                             int date,
                             int number_plays)
{
    fin.clear();
    fin.seekg(0, std::ios::beg);
    int code, duration,length_name, time_total;
    while (true)
    {
        // 866151      dropsactives   00:42
        fin >> code;
        if (fin.eof())break;
        if (not(label_code == code))
        {
            fin.ignore(50, '\n');
            continue;
        }
        fout<< std::setw(5) <<"" ;
        print_date(fout, date, DATE_LENGTH, (LINE_WIDTH-5)/COLUMNS2);
        fout << label_code ;
        print_spaces(fout, 6, (LINE_WIDTH-5)/COLUMNS2);
        read_print_name(fout, fin ,length_name);
        print_spaces(fout, length_name, (LINE_WIDTH-5)/COLUMNS2);
        duration = read_time_minute(fin);
        print_time_minute(fout, duration);
        print_spaces(fout, 5, (LINE_WIDTH-5)/COLUMNS2);
        fout << std::setw( (LINE_WIDTH-5)/COLUMNS2) << number_plays;
        time_total= duration*number_plays;
        print_time(fout, time_total);
        fout <<std::endl;
    }
}

void get_information_reproduction(std::ofstream& fout,
                                  std::ifstream& fin,
                                  std::ifstream& fin2,
                                  char code_char,
                                  int code_int,
                                  int& label_code,
                                  int& number_plays)
{
    fin.clear();
    fin.seekg(0, std::ios::beg);
    int number_code, date,label;
    char letter;
    while (true)
    {
        // 28/02/2025  E6696      888106      244
        date = read_date(fin);
        if (fin.eof()) break;
        fin >> letter >> number_code;
        if (not(letter == code_char and number_code == code_int and label== label_code))
        {
            fin.ignore(50, '\n');
            continue;
        }
        fin >> label >> number_plays;
        print_search_info_label(fout,fin2, label_code, date, number_plays);

    }
}

void print_report(const char* output_file_path,
                  const char* input_label_path,
                  const char* input_channel_path,
                  const char* input_reproductions_path,
                  double label_rate)
{
    std::ofstream output_file;
    std::ifstream input_label_file, input_channel_file, input_reproductions_file;
    open_output_file(output_file, output_file_path);
    open_input_file(input_label_file, input_label_path);
    open_input_file(input_channel_file, input_channel_path);
    open_input_file(input_reproductions_file, input_reproductions_path);
    print_title(output_file, "PLATAFORMA TP_TWITCH", "TARIFA POR DURACION DE LAS ETIQUETAS: ", label_rate);
    int i = 0, number_channel = 1, code_int, creation_date, reproduction_date, label_code, number_plays;
    double rating;
    char code_char, c;
    while (true)
    {
        creation_date = read_date(input_channel_file);
        if (input_channel_file.eof()) break;
        print_header(output_file,
                     input_channel_file,
                     number_channel,
                     code_char,
                     code_int,
                     rating,
                     creation_date);
        while (true)
        {
            input_channel_file.get(c) ;
            if (c == '\n' or input_channel_file.eof()) break;
            input_channel_file >> label_code;

            get_information_reproduction(output_file,
                                         input_reproductions_file,
                                         input_label_file,
                                         code_char,
                                         code_int,
                                         label_code,
                                         number_plays);
        }
        print_line(output_file, LINE_WIDTH, '=');
    }
    output_file.close();
    input_label_file.close();
    input_channel_file.close();
    input_reproductions_file.close();
}

void print_title(std::ofstream& fout, const char* title, const char* subtitles, double label_rate)
{
    fout << std::setw((LINE_WIDTH + TITLE_LENGTH) / 2) << title << std::endl;
    fout << std::setw(LINE_WIDTH / 2) << subtitles << label_rate << " POR CADA MINUTO Y FRACCION" << std::endl;
    print_line(fout,LINE_WIDTH, '=');
}
