#include "Functions.hpp"

void open_output_file(std::ofstream& fout, const char* file_path)
{
    fout.open(file_path);
    if (not fout.is_open())
    {
        std::cout << "Error : Could not file open " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& fin, const char* file_path)
{
    fin.open(file_path);
    if (not fin.is_open())
    {
        std::cout << "Error : Could not file open " << file_path << std::endl;
        std::exit(1);
    }
}

void print_spaces(std::ofstream& fout, int extra, int width)
{
    for (int i = 0; i < width - extra; i++) fout.put(' ');
}

int read_time(std::ifstream& fin)
{
    int hh, mm, ss;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

int read_date(std::ifstream& fin)
{
    int dd, mm, yy;
    char c;
    fin >> dd >> c >> mm >> c >> yy;
    return yy * 10000 + mm * 100 + dd;
}

void print_date(std::ofstream& fout, int date, int width)
{
    fout << std::setfill('0') << std::setw(2) << std::right << date % 100 << '/'
        << std::setw(2) << (date % 10000) / 100 << '/'
        << date / 10000 << std::setfill(' ') << std::left;
    print_spaces(fout, 10, width);
}

void print_time(std::ofstream& fout, int time, int width)
{
    fout << std::setfill('0') << std::setw(2) << std::right << time / 3600 << ':'
        << std::setw(2) << (time % 3600) / 60 << ':'
        << std::setw(2) << time % 60 << std::setfill(' ') << std::left;
    print_spaces(fout, 8, width);
}

void print_text(std::ofstream& fout, const char* text, int width)
{
    fout << std::left << std::setw(width) << text;
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void insertion_sort(int* codes_streams,
                    int* durations_streams,
                    int* languages_streams,
                    char* codes_char_categories,
                    int* codes_int_categories,
                    int& size_streams,
                    int code_stream,
                    int duration_time,
                    int code_language,
                    char code_char,
                    int code_int)
{
    int i = size_streams - 1;
    while (i >= 0 and codes_streams[i] > code_stream)
    {
        codes_streams[i + 1] = codes_streams[i];
        durations_streams[i + 1] = durations_streams[i];
        languages_streams[i + 1] = languages_streams[i];
        codes_char_categories[i + 1] = codes_char_categories[i];
        codes_int_categories[i + 1] = codes_int_categories[i];
        i--;
    }
    codes_streams[i + 1] = code_stream;
    durations_streams[i + 1] = duration_time;
    languages_streams[i + 1] = code_language;
    codes_char_categories[i + 1] = code_char;
    codes_int_categories[i + 1] = code_int;
    size_streams++;
}


void read_streams_file(const char* file_path,
                       int* codes_streams,
                       int* durations_streams,
                       int* languages_streams,
                       char* codes_char_categories,
                       int* codes_int_categories,
                       int& size_streams)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int code_stream, duration_time, code_language, code_int;
    char code_char;
    while (true)
    {
        //803100    1:22:25    4003    C1072
        fin >> code_stream;
        if (fin.eof()) break;
        duration_time = read_time(fin);
        fin >> code_language >> code_char >> code_int;
        insertion_sort(codes_streams,
                       durations_streams,
                       languages_streams,
                       codes_char_categories,
                       codes_int_categories,
                       size_streams,
                       code_stream,
                       duration_time,
                       code_language,
                       code_char,
                       code_int);
    }
    fin.close();
}

void print_data_streams_file(const char* file_path,
                             int* codes_streams,
                             int* durations_streams,
                             int* languages_streams,
                             char* codes_char_categories,
                             int* codes_int_categories,
                             int size_streams)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "ARRAYS STREAMS_FILE" << std::endl;
    print_line(fout, 60, '=');
    int width = 60 / 4;
    print_text(fout, "CODES", width);
    print_text(fout, "DURATIONS", width);
    print_text(fout, "LANGUAGES", width);
    print_text(fout, "CODE CATEGORY", width);
    fout << std::endl;
    for (int i = 0; i < size_streams; i++)
    {
        fout << std::setw(width) << codes_streams[i];
        print_time(fout, durations_streams[i], width);
        fout << std::setw(width) << languages_streams[i]
            << codes_char_categories[i] << codes_int_categories[i];
        print_spaces(fout, 5, width);
        fout << std::endl;
    }
    fout.close();
}

void ignore_character(std::ifstream& fin, char delimiter)
{
    char c;
    fin >> std::ws;
    while (fin.get(c) and c != delimiter);
}

int find_index(int* codes_streams, int size, int code_stream)
{
    for (int i = 0; i < size; i++) if (codes_streams[i] == code_stream) return i;
    return NOT_FOUND;
}

void update_arrays_date(int* old_date, int* new_date, int date, int index)
{
    if (new_date[index] == 0 or new_date[index] < date) new_date[index] = date;
    if (old_date[index] == 0 or old_date[index] > date) old_date[index] = date;
}

void return_avg_array(double* avg_rating, double* avg_drop_off, int size, int* number_plays)
{
    for (int i = 0; i < size; i++)
    {
        if (number_plays[i] != 0)
        {
            avg_rating[i] /= number_plays[i];
            avg_drop_off[i] = avg_drop_off[i] * 100 / number_plays[i];
        }
    }
}

void read_dynamic_part(std::ifstream& fin,
                       int* codes_streams,
                       int* old_date,
                       int* new_date,
                       double* avg_rating,
                       double* avg_drop_off,
                       int* number_plays,
                       int size_streams)
{
    int code_stream, date, init_hour, index;
    double rating, drop_off;
    char c;
    while (true)
    {
        fin.get(c);
        if (c == '\n' or fin.eof()) break;
        //   738184    1/9/2025    15:13:35    3.38    0.628
        fin >> code_stream;
        date = read_date(fin);
        init_hour = read_time(fin);
        fin >> rating >> drop_off;
        index = find_index(codes_streams, size_streams, code_stream);
        if (index != NOT_FOUND)
        {
            update_arrays_date(old_date, new_date, date, index);
            avg_rating[index] += rating;
            avg_drop_off[index] += drop_off;
            number_plays[index]++;
        }
        else std::cout << "No founded stream code :  " << code_stream << std::endl;
    }
}

void read_date_channels_file(const char* file_path,
                             int* codes_streams,
                             int* old_date,
                             int* new_date,
                             double* avg_rating,
                             double* avg_drop_off,
                             int* number_plays,
                             int size_streams)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int dd;
    while (true)
    {
        // 1/10/2022    A1911    AdmiralBulldog
        fin >> dd;
        if (fin.eof()) break;
        ignore_character(fin, ' ');
        ignore_character(fin, ' ');
        ignore_character(fin, ' ');
        read_dynamic_part(fin,
                          codes_streams,
                          old_date,
                          new_date,
                          avg_rating,
                          avg_drop_off,
                          number_plays,
                          size_streams);
    }
    return_avg_array(avg_rating, avg_drop_off, size_streams, number_plays);
    fin.close();
}

void print_header_report(std::ofstream& fout, bool change_title)
{
    fout << std::right << std::setw((LINE_WIDTH + 26) / 2) << "PLATAFORMA DE STREAMING TP" << std::endl;
    if (change_title)
    {
        fout << std::setw((LINE_WIDTH + 79) / 2)
            << "DETALLE COMPLETO DE REPORDUCCION DE STREAMS ORDENADOS POR CATEGORIA Y TASA DROP" << std::endl;
    }
    else fout << std::setw((LINE_WIDTH + 45) / 2) << "DETALLE COMPLETO DE REPRODUCCIONES DE STREAMS" << std::endl;
    print_line(fout, LINE_WIDTH, '=');
    int width = LINE_WIDTH / COLUMNS;
    print_text(fout, "STREAM", width);
    print_text(fout, "IDIOMA", width);
    print_text(fout, "CATEGORIA", width);
    print_text(fout, "DURACION", width);
    print_text(fout, "REP.ANTIGUA", width);
    print_text(fout, "REP.RECIENTE", width);
    print_text(fout, "PROM.RAT.CAL", width);
    print_text(fout, "PROM.TASA.DROP-OFF", width);
    print_text(fout, "#REPR.", width);
    print_text(fout, "TOT.REPR.", width);
    fout << std::endl;
    print_line(fout, LINE_WIDTH, '-');
}

int find_index_max(int* duration_streams, int size)
{
    int number = 0, index;
    for (int i = 0; i < size; i++)
    {
        if (number == 0 or number < duration_streams[i])
        {
            number = duration_streams[i];
            index = i;
        }
    }
    return index;
}

int find_index_min(int* duration_streams, int size)
{
    int number = 0, index;
    for (int i = 0; i < size; i++)
    {
        if (number == 0 or number > duration_streams[i])
        {
            number = duration_streams[i];
            index = i;
        }
    }
    return index;
}

void print_resume(std::ofstream& fout, int* codes_streams, int* duration_streams, int size)
{
    int index_max, index_min;
    index_max = find_index_max(duration_streams, size);
    index_min = find_index_min(duration_streams, size);
    print_line(fout, LINE_WIDTH, '-');
    fout << "RESUMEN: " << std::endl;
    fout << "STREAM CON MAYOR DURACION     " << codes_streams[index_max] << " - ";
    print_time(fout, duration_streams[index_max], 3);
    fout << "  hrs." << std::endl;
    fout << "STREAM CON MENOR DURACION     " << codes_streams[index_min] << " - ";
    print_time(fout, duration_streams[index_min], 3);
    fout << "  hrs." << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_report(const char* file_path,
                  int* codes_streams,
                  int* durations_streams,
                  int* languages_streams,
                  char* codes_char_categories,
                  int* codes_int_categories,
                  int& size_streams,
                  int* old_date,
                  int* new_date,
                  double* avg_rating,
                  double* avg_drop_off,
                  int* number_plays,
                  bool change_title,
                  bool resume)
{
    std::ofstream fout;
    fout.open(file_path);
    print_header_report(fout, change_title);
    fout << std::fixed << std::setprecision(2);
    int width = LINE_WIDTH / COLUMNS;
    for (int i = 0; i < size_streams; i++)
    {
        fout << std::setw(width) << codes_streams[i] << std::setw(width) << languages_streams[i]
            << codes_char_categories[i] << codes_int_categories[i];
        print_spaces(fout, 6, width);
        print_time(fout, durations_streams[i], width);
        print_date(fout, old_date[i], width);
        if (old_date[i] == 0) fout << std::setw(3) << "";
        print_date(fout, new_date[i], width);
        if (new_date[i] == 0) fout << std::setw(3) << "";
        fout << std::setw(width) << avg_rating[i] << std::right << std::setw(5) << avg_drop_off[i] << "%";
        print_spaces(fout, 3, width);
        fout << std::left << std::setw(width) << number_plays[i];
        print_time(fout, number_plays[i] * durations_streams[i], width);
        fout << std::endl;
    }
    if (resume) print_resume(fout, codes_streams, durations_streams, size_streams);
    fout.close();
}

void swap(int& value1, int& value2)
{
    int temp = value1;
    value1 = value2;
    value2 = temp;
}

void swap(double& value1, double& value2)
{
    double temp = value1;
    value1 = value2;
    value2 = temp;
}

void swap(char& value1, char& value2)
{
    char temp = value1;
    value1 = value2;
    value2 = temp;
}


void selection_sort(int* codes_streams,
                    int* durations_streams,
                    int* languages_streams,
                    char* codes_char_categories,
                    int* codes_int_categories,
                    int& size_streams,
                    int* old_date,
                    int* new_date,
                    double* avg_rating,
                    double* avg_drop_off,
                    int* number_plays)
{
    for (int i = 0; i < size_streams - 1; i++)
    {
        int min_index = i;
        for (int j = i + 1; j < size_streams; j++)
        {
            if (codes_char_categories[j] < codes_char_categories[min_index]
                or codes_char_categories[j] == codes_char_categories[min_index]
                and codes_int_categories[j] < codes_int_categories[min_index]
                or codes_int_categories[j] == codes_int_categories[min_index]
                and avg_drop_off[j] > avg_drop_off[min_index])
                min_index = j;
        }
        swap(codes_streams[i], codes_streams[min_index]);
        swap(durations_streams[i], durations_streams[min_index]);
        swap(languages_streams[i], languages_streams[min_index]);
        swap(codes_char_categories[i], codes_char_categories[min_index]);
        swap(codes_int_categories[i], codes_int_categories[min_index]);
        swap(old_date[i], old_date[min_index]);
        swap(new_date[i], new_date[min_index]);
        swap(avg_rating[i], avg_rating[min_index]);
        swap(avg_drop_off[i], avg_drop_off[min_index]);
        swap(number_plays[i], number_plays[min_index]);
    }
}