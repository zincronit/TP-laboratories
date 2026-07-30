#include "Functions.hpp"

void open_output_file(std::ofstream& fout, const char* file_path)
{
    fout.open(file_path, std::ios::out);
    if (not fout.is_open())
    {
        std::cout << "Error: could not open file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& fin, const char* file_path)
{
    fin.open(file_path, std::ios::in);
    if (not fin.is_open())
    {
        std::cout << "Error: could not open file " << file_path << std::endl;
        std::exit(1);
    }
}

void print_spaces(std::ofstream& fout, int extra, int width)
{
    for (int i = 0; i < width - extra; i++) fout.put(' ');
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

int read_date(std::ifstream& fin)
{
    int dd, mm, yy;
    char c;
    fin >> dd >> c >> mm >> c >> yy;
    return yy * 10000 + mm * 100 + dd;
}

void print_date(std::ofstream& fout, int date, int width)
{
    fout << std::right << std::setfill('0') << std::setw(2) << date % 100 << '/'
        << std::setw(2) << (date % 10000) / 100 << '/'
        << std::setw(4) << date / 10000 << std::setfill(' ') << std::left;
    print_spaces(fout, 10, width);
}

int read_time(std::ifstream& fin)
{
    int hh, mm, ss;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

void print_time(std::ofstream& fout, int time, int width)
{
    fout << std::right << std::setfill('0') << std::setw(2) << time / 3600 << ':'
        << std::setw(2) << (time % 3600) / 60 << ':'
        << std::setw(2) << time % 60 << std::left << std::setfill(' ');
    print_spaces(fout, 8, width);
}

void ignore_character(std::ifstream& fin, char delimiter)
{
    char c;
    fin >> std::ws;
    while (fin.get(c) and c != delimiter);
}

void read_data_stream_file(const char* file_path,
                           int* stream_codes,
                           int* stream_durations,
                           int* language_codes,
                           char* char_codes,
                           int* int_codes,
                           int& size)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    // 992165    1:30:50    3009    I1015
    int code = 0;
    while (true)
    {
        fin >> code;
        if (fin.eof()) break;
        stream_durations[size] = read_time(fin);
        fin >> language_codes[size] >> char_codes[size] >> int_codes[size];
        stream_codes[size] = code;
        size++;
    }
    fin.close();
}

void print_arrays_stream(const char* file_path,
                         int* stream_codes,
                         int* stream_durations,
                         int* language_codes,
                         char* char_codes,
                         int* int_codes,
                         int size)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "ARRAYS DATA STREAMS.TXT" << std::endl;
    print_line(fout, 80, '=');
    int width = 80 / 4;
    print_text(fout, "STREAM CODE", width);
    print_text(fout, "STREAM DURATION", width);
    print_text(fout, "LANGUAGE CODE", width);
    print_text(fout, "CATEGORY CODE", width);
    fout << std::endl;
    print_line(fout, 80, '-');
    for (int i = 0; i < size; i++)
    {
        fout << std::setw(width) << stream_codes[i];
        print_time(fout, stream_durations[i], width);
        fout << std::setw(width) << language_codes[i] << char_codes[i] << int_codes[i] << std::endl;
    }
    fout.close();
}

int find_index(int* array, int size, int value)
{
    for (int i = 0; i < size; i++)
    {
        if (array[i] == value) return i;
    }
    return NOT_FOUND;
}

void update_arrays(int* oldest_streams,
                   int* newest_streams,
                   double* avg_rating,
                   double* avg_drop_off,
                   int* reproduction_counts,
                   int date,
                   double rating,
                   double drop_off,
                   int index)
{
    if (oldest_streams[index] == 0 or oldest_streams[index] > date) oldest_streams[index] = date;
    if (newest_streams[index] == 0 or newest_streams[index] < date) newest_streams[index] = date;
    avg_rating[index] += rating;
    avg_drop_off[index] += drop_off;
    reproduction_counts[index]++;
}

void read_dynamic_part(std::ifstream& fin,
                       int* stream_codes,
                       int size,
                       int* oldest_streams,
                       int* newest_streams,
                       double* avg_rating,
                       double* avg_drop_off,
                       int* reproduction_counts)
{
    int code = 0, date = 0, time = 0, index_code;
    double rating = 0.0, drop_off = 0.0, trash;
    while (true)
    {
        char c;
        fin.get(c);
        if (c == '\n' or fin.eof()) break;
        // 738184    1/9/2025    15:13:35    3.38    0.628
        fin >> code;
        index_code = find_index(stream_codes, size, code);
        if (index_code == NOT_FOUND)
        {
            for (int i = 0; i < 3; i++) ignore_character(fin, ' ');
            fin >> trash;
            std::cout << "not exist index code : " << code << std::endl;
            continue;
        }
        date = read_date(fin);
        time = read_time(fin);
        fin >> rating >> drop_off;
        update_arrays(oldest_streams,
                      newest_streams,
                      avg_rating,
                      avg_drop_off,
                      reproduction_counts,
                      date,
                      rating,
                      drop_off,
                      index_code);
    }
}

void find_averages(double* avg_rating, double* avg_drop_off, int* reproduction_counts, int size)
{
    for (int i = 0; i < size; i++)
    {
        if (reproduction_counts[i] != 0)
        {
            avg_rating[i] /= reproduction_counts[i];
            avg_drop_off[i] = (100 * avg_drop_off[i]) / reproduction_counts[i];
        }
    }
}

void read_join_data_channels_file(const char* file_path,
                                  int* stream_codes,
                                  int size,
                                  int* oldest_streams,
                                  int* newest_streams,
                                  double* avg_rating,
                                  double* avg_drop_off,
                                  int* reproduction_counts)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    while (true)
    {
        // 1/10/2022    A1911    AdmiralBulldog
        ignore_character(fin, ' ');
        if (fin.eof()) break;
        ignore_character(fin, ' ');
        ignore_character(fin, ' ');
        read_dynamic_part(fin,
                          stream_codes,
                          size,
                          oldest_streams,
                          newest_streams,
                          avg_rating,
                          avg_drop_off,
                          reproduction_counts);
    }
    find_averages(avg_rating, avg_drop_off, reproduction_counts, size);
    fin.close();
}

void print_title(std::ofstream& fout,
                 bool change_title)
{
    print_line(fout,LINE_WIDTH, '=');
    fout << std::right;
    if (not change_title)
    {
        fout << std::setw((LINE_WIDTH + 26) / 2) << "PLATAFORMA DE STREAMING TP" << std::endl;
        fout << std::setw((LINE_WIDTH + 43) / 2) << "DETALLE COMPLETO DE REPRODUCCION DE STREAMS" << std::endl;
    }
    else
    {
        fout << std::setw((LINE_WIDTH + 43) / 2) << "DETALLE COMPLETO DE REPRODUCCION DE STREAMS" << std::endl;
        fout << std::setw((LINE_WIDTH + 36) / 2) << "ORDENADO POR IDIOMAS Y TASA DROP-OFF" << std::endl;
    }
    print_line(fout, LINE_WIDTH, '=');
}

void print_headers(std::ofstream& fout)
{
    int width = LINE_WIDTH / COLUMNS;
    print_text(fout, "STREAM", width);
    print_text(fout, "IDIOMA", width);
    print_text(fout, "CATEGORIA", width);
    print_text(fout, "REP.ANTIGUA", width);
    print_text(fout, "REP.RECIENTE", width);
    print_text(fout, "PROM.RAT.CAL", width);
    print_text(fout, "PROM.TASA.DROP-OFF", width + 5);
    print_text(fout, "DURAC.", width);
    print_text(fout, "#REPR.", width);
    print_text(fout, "TOT.REPR.", width);
    fout << std::endl;
    print_line(fout,LINE_WIDTH, '-');
}

void find_max_min_duration(int& shortest_stream_duration,
                           int& longest_stream_duration,
                           int& max_code,
                           int& min_code,
                           int* stream_codes,
                           int* stream_durations,
                           int size)
{
    for (int i = 0; i < size; i++)
    {
        if (shortest_stream_duration == 0 or shortest_stream_duration > stream_durations[i])
        {
            shortest_stream_duration = stream_durations[i];
            min_code = stream_codes[i];
        }
        if (longest_stream_duration == 0 or longest_stream_duration < stream_durations[i])
        {
            longest_stream_duration = stream_durations[i];
            max_code = stream_codes[i];
        }
    }
}

void print_resume(std::ofstream& fout,
                  int shortest_stream_duration,
                  int longest_stream_duration,
                  int max_stream_duration_code,
                  int min_stream_duration_code)
{
    int width = LINE_WIDTH / COLUMNS;
    print_line(fout, LINE_WIDTH, '-');
    fout << "STREAM CON MAYOR DURACION:   " << max_stream_duration_code << " - ";
    print_time(fout, longest_stream_duration, width);
    fout << std::endl;
    fout << "STREAM CON MENOR DURACION:   " << min_stream_duration_code << " - ";
    print_time(fout, shortest_stream_duration, width);
    fout << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_report(const char* file_path,
                  int* stream_codes,
                  int* stream_durations,
                  int* language_codes,
                  char* char_codes,
                  int* int_codes,
                  int size,
                  int* oldest_streams,
                  int* newest_streams,
                  double* avg_rating,
                  double* avg_drop_off,
                  int* reproduction_counts,
                  bool change_title,
                  bool whithout_resume,
                  int shortest_stream_duration,
                  int longest_stream_duration,
                  int max_stream_duration_code,
                  int min_stream_duration_code)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    print_title(fout, change_title);
    print_headers(fout);
    fout << std::fixed << std::setprecision(2);
    int width = LINE_WIDTH / COLUMNS;
    for (int i = 0; i < size; i++)
    {
        fout << " " << std::setw(width) << stream_codes[i]
            << std::setw(width) << language_codes[i] << char_codes[i] << int_codes[i];
        print_spaces(fout, 5, width);
        if (reproduction_counts[i] > 0)
        {
            print_date(fout, oldest_streams[i], width);
            print_date(fout, newest_streams[i], width);
            fout << avg_rating[i] << std::right << std::setw(width) << avg_drop_off[i]
                << std::left << std::setw(width) << '%';
        }
        else
        {
            print_text(fout, "-", width);
            print_text(fout, "-", width);
            print_text(fout, "-", width);
            print_text(fout, "-", width + 4);
        }
        print_time(fout, stream_durations[i], width);
        fout << std::setw(width) << reproduction_counts[i];
        print_time(fout, stream_durations[i] * reproduction_counts[i], width);
        fout << std::endl;
    }
    if (not whithout_resume)
    {
        print_resume(fout,
                     shortest_stream_duration,
                     longest_stream_duration,
                     max_stream_duration_code,
                     min_stream_duration_code);
    }
    fout.close();
}

void swap(int& value1, int& value2)
{
    int temp = value1;
    value1 = value2;
    value2 = temp;
}

void swap(double& value, double& value2)
{
    double temp = value;
    value = value2;
    value2 = temp;
}

void swap(char& value, char& value2)
{
    char temp = value;
    value = value2;
    value2 = temp;
}

// void insertion_sort(int* stream_codes,
//                     int* stream_durations,
//                     int* language_codes,
//                     char* char_codes,
//                     int* int_codes,
//                     int size,
//                     int* oldest_streams,
//                     int* newest_streams,
//                     double* avg_rating,
//                     double* avg_drop_off,
//                     int* reproduction_counts)
// {
//     for ( int i = 0; i < size-1; i++)
//     {
//
//     }
// }

void bubble_sort(int* stream_codes,
                 int* stream_durations,
                 int* language_codes,
                 char* char_codes,
                 int* int_codes,
                 int size,
                 int* oldest_streams,
                 int* newest_streams,
                 double* avg_rating,
                 double* avg_drop_off,
                 int* reproduction_counts)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (language_codes[j] > language_codes[j + 1] or
                (language_codes[j] == language_codes[j + 1] and
                    avg_drop_off[j] < avg_drop_off[j + 1]))
            {
                swap(stream_codes[j], stream_codes[j+1]);
                swap(stream_durations[j], stream_durations[j+1]);
                swap(language_codes[j], language_codes[j+1]);
                swap(char_codes[j], char_codes[j+1]);
                swap(int_codes[j], int_codes[j+1]);
                swap(oldest_streams[j], oldest_streams[j+1]);
                swap(newest_streams[j], newest_streams[j+1]);
                swap(avg_rating[j], avg_rating[j+1]);
                swap(avg_drop_off[j], avg_drop_off[j+1]);
                swap(reproduction_counts[j], reproduction_counts[j+1]);

            }
        }
    }
}
