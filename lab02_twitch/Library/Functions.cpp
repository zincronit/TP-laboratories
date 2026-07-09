#include "Functions.hpp"

void open_output_file(std::ofstream& fout, const char* file_path)
{
    fout.open(file_path, std::ios::out);
    if (not fout.is_open())
    {
        std::cout << "Error: Could not open output file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& fin, const char* file_path)
{
    fin.open(file_path, std::ios::in);
    if (not fin.is_open())
    {
        std::cout << "Error: Could not open input file " << file_path << std::endl;
        std::exit(1);
    }
}

int read_date()
{
    int dd, mm, yy;
    char c;
    std::cin >> yy >> c >> mm >> c >> dd;
    return yy * 10000 + mm * 100 + dd;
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
    fout << std::right << std::setfill('0') << std::setw(2) << date % 100 << '/' << std::setw(2)
        << (date % 10000) / 100 << '/' << date / 10000 << std::left << std::setfill(' ');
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
    fout << std::right << std::setfill('0') << std::setw(2) << time / 3600 << ':' << std::setw(2)
        << (time % 3600) / 60 << ':' << std::setw(2) << time % 60 << std::left << std::setfill(' ');
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void print_spaces(std::ofstream& fout, int extra_length, int width)
{
    for (int i = 0; i < width - extra_length; i++) fout.put(' ');
}

bool is_valid_date(int date, int start_date, int end_date)
{
    return date > start_date and date < end_date;
}

void read_print_name(std::ifstream& fin, std::ofstream& fout, int& length_name)
{
    char c;
    length_name = 0;
    fin >> std::ws;
    while (true)
    {
        fin.get(c);
        if (c >= 'a' and c <= 'z') c = c - 32;
        if (c == ' ') break;
        fout.put(c);
        length_name++;
    }
}

void print_body(std::ifstream& fin, std::ofstream& fout, int& duration_views, double& pay_duration,
                int& total_reproductions, double& pay_publicity, double minute_rate)
{
    int date_stream, time_duration, number_reproductions;
    double pay_stream = 0.0;
    char c;
    while (true)
    {
        fin.get(c);
        if (c == '\n') break;
        // 16/07/2025   00:25:55   1396
        date_stream = read_date(fin);
        time_duration = read_time(fin);
        fin >> number_reproductions ;
        pay_stream= time_duration * minute_rate/60.0;
        fout << std::setw(10) << "" << std::left;
        print_date(fout, date_stream);
        print_spaces(fout, DATE_LENGTH, (LINE_WIDTH - 10) / (COLUMNS - 2));
        print_time(fout, time_duration);
        print_spaces(fout, TIME_LENGTH, (LINE_WIDTH - 10) / (COLUMNS - 2));
        fout << std::setw((LINE_WIDTH - 10) / (COLUMNS - 2)) <<std::fixed << std::setprecision(2) << pay_stream
            << std::setw((LINE_WIDTH - 10) / (COLUMNS - 2)) << number_reproductions << std::endl;
    }
    print_line(fout, LINE_WIDTH, '-');
}


void print_header2(std::ofstream& fout)
{
    fout << std::setw(4) << "ULTIMAS REPORDUCCIONES" << std::endl;
    fout << std::setw(10) << "" << std::setw((LINE_WIDTH - 10) / (COLUMNS - 2)) << "FECHA DE PUBLICACION"
        << std::setw((LINE_WIDTH - 10) / (COLUMNS - 2)) << "TIEMPO DE DURACION"
        << std::setw((LINE_WIDTH - 10) / (COLUMNS - 2)) << "INGRESO POR DURACION"
        << std::setw((LINE_WIDTH - 10) / (COLUMNS - 2)) << "NUMERO DE REPRODUCCIONES" << std::endl;
}

void print_header(std::ifstream& fin, std::ofstream& fout, int date, int& number_canal)
{
    fout << "CANAL No. " << number_canal << std::endl;
    number_canal++;
    fout << std::setw(6) << "" << std::left << std::setw((LINE_WIDTH - 6) / COLUMNS) << "NOMBRE"
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << "CODIGO" << std::setw((LINE_WIDTH - 6) / COLUMNS) << "CREADO EL"
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << "SEGUIDORES NUEVOS POR MES"
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << "VISITAS NUEVAS POR MES"
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << "MAXIMO DE ESPECTADORES" << std::endl;
    int code, new_followers, visit_month, max_viewers, length_name;
    char letter;
    fin >> letter >> code;
    fout << std::setw(6) << " ";
    read_print_name(fin, fout, length_name);
    fin >> new_followers >> visit_month >> max_viewers;
    print_spaces(fout, length_name, (LINE_WIDTH - 6) / COLUMNS);
    fout << letter << code;
    print_spaces(fout, ID_LENGTH, (LINE_WIDTH - 6) / COLUMNS);
    print_date(fout, date);
    print_spaces(fout,DATE_LENGTH, (LINE_WIDTH - 6) / COLUMNS);
    fout << std::setw((LINE_WIDTH - 6) / COLUMNS) << new_followers
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << visit_month
        << std::setw((LINE_WIDTH - 6) / COLUMNS) << max_viewers << std::endl;
    print_line(fout, LINE_WIDTH, '-');
    print_header2(fout);
}


void print_title(std::ofstream& fout, const char* title, const char* subtitle, const char* subtitle2,
                 const char* subtitle3, const char* subtitle4, int start_date, int end_date, double viewer_rate,
                 double minute_rate)
{
    fout << std::setw((LINE_WIDTH + TITLE_LENGTH) / 2) << title << std::endl;
    fout << std::setw((LINE_WIDTH + SUBTITLE_LENGTH) / 2) << subtitle << std::endl;
    fout << std::setw(LINE_WIDTH / 2) << subtitle2;
    print_date(fout, start_date);
    fout << " Y EL ";
    print_date(fout, end_date);
    fout << std::right << std::endl;
    fout << std::setw(LINE_WIDTH / 2) << subtitle3 << viewer_rate << " POR CADA 1000 REPRODUCCIONES Y FRACCION" <<
        std::endl;
    fout << std::setw(LINE_WIDTH / 2) << subtitle4 << minute_rate << " POR CADA MINUTO Y FRACCION" << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}


void print_report(const char* output_file_path, const char* input_file_path, int start_date, int end_date,
                  double viewer_rate, double minute_rate)
{
    std::ofstream output_file;
    std::ifstream input_file;
    open_output_file(output_file, output_file_path);
    open_input_file(input_file, input_file_path);
    print_title(output_file, "PLATAFORMA TP_TWITCH", "REGISTRO DE LOS CANANLES AFILIADOS"
                , "FECHAS DE CREACION ENTRE EL ", "TARIFA POR NUMERO DE REPRODUCCIONES: "
                , "TARIFA POR DURACION DEL STREAM: ", start_date, end_date, viewer_rate, minute_rate);
    int date = 0, number_canal = 1, i = 0;
    int duration_views = 0, total_reproductions = 0;
    double pay_duration = 0, pay_publicity = 0;
    while (true)
    {
        date = read_date(input_file);
        if (input_file.eof()) break;
        if (not is_valid_date(date, start_date, end_date))
        {
            input_file.ignore(400, '\n');
            continue;
        }
        print_header(input_file, output_file, date, number_canal);
        print_body(input_file, output_file, duration_views, pay_duration
            , total_reproductions, pay_publicity, minute_rate);
         // i++;
         //if (i==1) break;
    }

    output_file.close();
    input_file.close();
}
