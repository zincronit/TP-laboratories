#include "Functions.hpp"

void open_output_file(std::ofstream& output_file, const char* file_path)
{
    output_file.open(file_path);
    if (not output_file.is_open())
    {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& input_file, const char* file_path)
{
    input_file.open(file_path);
    if (not input_file.is_open())
    {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}

void print_spaces(std::ofstream& fout, int extra_length, int width)
{
    for (int i = 0; i < width - extra_length; i++) fout.put(' ');
}

int read_date(std::ifstream& fin)
{
    int dd, mm, yy;
    char c;
    fin >> dd;
    if (fin.eof()) return -1;
    fin >> c >> mm >> c >> yy;
    return yy * 10000 + mm * 100 + dd;
}

void print_date(std::ofstream& fout, int date, int width)
{
    fout << std::right << std::setfill('0') << std::setw(2) << date % 100 << '/'
        << std::setw(2) << (date % 10000) / 100 << '/'
        << date / 10000 << std::setfill(' ') << std::left;
    print_spaces(fout, 10, width);
}

int read_time(std::ifstream& fin)
{
    int mm, ss;
    char c;
    fin >> mm >> c >> ss;
    return mm * 60 + ss;
}

void print_time(std::ofstream& fout, int time,int width)
{
    fout << std::right << std::setfill('0') << std::setw(3) << time / 3600 << ':'
        << std::setw(2) << (time % 3600) / 60 << ':'
        << std::setw(2) << time % 60 << std::setfill(' ') << std::left;
    print_spaces(fout, 8, width);
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void print_title(std::ofstream& fout, const char* title,
                 const char* subtitle,
                 double rate)
{
    fout << std::setw((LINE_WIDTH + TITLE_LENGTH) / 2) << title << std::endl;
    fout << std::setw((LINE_WIDTH + SUBTITLE_LENGTH) / 2) << subtitle;
    fout << rate << " POR CADA MINUTO Y FRACCION" << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void ignore_characters(std::ifstream& fin, char delimiter)
{
    fin >> std::ws;
    char c;
    while (fin.get(c) && c != delimiter);
}

void read_data_channels_file(const char* file_path,
                             int* dates,
                             int* codes_ints,
                             char* codes_chars,
                             double* ratings,
                             int* rating_percentage,
                             int& size_channels)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int date;
    double rating;
    while (true)
    {
        //06/01/2022      G2281      Gaules      3.93      501133-867160-614102
        date = read_date(fin);
        if (fin.eof()) break;
        fin >> codes_chars[size_channels];
        fin >> codes_ints[size_channels];
        ignore_characters(fin, ' ');
        fin >> ratings[size_channels];
        dates[size_channels] = date;
        ignore_characters(fin, '\n');
        rating = ratings[size_channels];
        if (rating <= 5 and rating > 4) rating_percentage[size_channels] = 30;
        if (rating <= 4 and rating > 3) rating_percentage[size_channels] = 20;
        if (rating <= 3 and rating > 2) rating_percentage[size_channels] = 0;
        if (rating <= 2 and rating > 1) rating_percentage[size_channels] = 25;
        size_channels++;
    }
    fin.close();
}

void read_data_labels_file(const char* file_path,
                           int* labels_code,
                           int* labels_durations,
                           int& size_labels)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int code;
    while (true)
    {
        fin >> code;
        if (fin.eof()) break;
        //803100    dropsenabled   01:27
        ignore_characters(fin, ' ');
        labels_durations[size_labels] = read_time(fin);
        labels_code[size_labels] = code;
        size_labels++;
    }
    fin.close();
}

void print_text(std::ofstream& fout, const char* text, int width)
{
    fout << std::left << std::setw(width) << text;
}

void verify_arrays_channels_file(const char* file_path,
                                 int* dates,
                                 int* codes_ints,
                                 char* codes_chars,
                                 double* ratings,
                                 int size)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "INFORME DE ARRAYS" << std::endl;
    print_line(fout, 60, '=');
    print_text(fout, "Fechas", 60 / 4);
    print_text(fout, "Codigos", 60 / 4);
    print_text(fout, "Ratings", 60 / 4);
    fout << std::endl;
    print_line(fout, 60, '-');
    fout << std::fixed;
    for (int i = 0; i < size; i++)
    {
        print_date(fout, dates[i], 60 / 4);
        fout << codes_chars[i] << codes_ints[i];
        print_spaces(fout, 5, 60 / 4);
        fout << std::setprecision(2) << ratings[i];
        fout << std::endl;
    }
    fout.close();
}

void verify_arrays_labels_file(const char* file_path,
                               int* labels_code,
                               int* labels_durations,
                               int size_labels)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "INFORME DE ARRAYS" << std::endl;
    print_line(fout, 40, '=');
    print_text(fout, "Codigos", 60 / 4);
    print_text(fout, "Duracion", 60 / 4);
    fout << std::endl;
    print_line(fout, 40, '-');

    for (int i = 0; i < size_labels; i++)
    {
        fout << std::setw(15) << labels_code[i]
            << std::right << std::setfill('0') << std::setw(2) << labels_durations[i] / 60 << ':' << std::setw(2) <<
            labels_durations[i] % 60 << std::left << std::setfill(' ');
        fout << std::endl;
    }
    fout.close();
}

int find_index_channel(int* codes_ints, char* codes_chars, int size, int code_int, char code_char)
{
    for (int i = 0; i < size; i++)
    {
        if (codes_chars[i] == code_char and codes_ints[i] == code_int) return i;
    }
    return NOT_FOUNDED;
}

int find_index_label(int* labels_code, int size, int code_label)
{
    for (int i = 0; i < size; i++)
    {
        if (labels_code[i] == code_label) return i;
    }
    return NOT_FOUNDED;
}


void join_data(const char* file_path,
               int* codes_ints,
               char* codes_chars,
               double* ratings,
               int* rating_percentage,
               int size_channels,
               int* labels_code,
               int* labels_durations,
               int size_labels,
               int* total_plays_channels,
               int* total_times_channels,
               double* payments_channels,
               int* total_plays_labels,
               int* total_times_labels,
               double label_duration_rate)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    int number, code_int, code_label, plays;
    char c, code_char;
    int index_channel, index_label;
    double new_rating;
    while (true)
    {
        //28/02/2025  E6696      888106      244
        fin >> number;
        if (fin.eof()) break;
        fin >> c >> number >> c >> number;
        fin >> code_char >> code_int >> code_label >> plays;
        index_channel = find_index_channel(codes_ints, codes_chars, size_channels, code_int, code_char);
        index_label = find_index_label(labels_code, size_labels, code_label);
        if (index_channel != NOT_FOUNDED and index_label != NOT_FOUNDED)
        {
            total_plays_channels[index_channel] += plays;
            total_times_channels[index_channel] += labels_durations[index_label] * plays;
            if (rating_percentage[index_channel] == 0) new_rating = ratings[index_channel];
            else if (rating_percentage[index_channel] == 25)
            {
                new_rating = ratings[index_channel] - rating_percentage[index_channel] / 100.0;
            }
            else new_rating = ratings[index_channel] + rating_percentage[index_channel] / 100.0;
            payments_channels[index_channel] += (labels_durations[index_label] * plays / 60.0) * new_rating *
                label_duration_rate;
        }
        if (index_label != NOT_FOUNDED)
        {
            total_plays_labels[index_label] += plays;
            total_times_labels[index_label] += labels_durations[index_label] * plays;
        }
    }
    fin.close();
}

void print_header_channel(std::ofstream& fout, int width)
{
    fout << "CANALES ADCRITOS A LA PLATAFORMA" << std::endl;
    print_line(fout, LINE_WIDTH, '-');
    print_text(fout, " ", 2 * width);
    print_text(fout, "RATING DE", width);
    print_text(fout, "NUMERO TOTAL", width);
    print_text(fout, "TIEMPO TOTAL DE", width);
    print_text(fout, "PORCENTAJE POR", width);
    print_text(fout, "INGRESOS POR REPRODUCCION", width);
    fout << std::endl;
    fout << "No.";
    print_text(fout, "CODIGO", width);
    print_text(fout, "FECHA DE CREACION", width);
    print_text(fout, "CALIDAD", width);
    print_text(fout, "DE REPRODUCCUIONES", width);
    print_text(fout, "REPRODUCCIONES", width);
    print_text(fout, "RATING DE CALIDAD", width);
    print_text(fout, "DE ETIQUETAS", width);
    fout << std::endl;
}

void print_info_channels(std::ofstream& fout,
                         int width,
                         int* dates,
                         int* codes_ints,
                         char* codes_chars,
                         double* ratings,
                         int* rating_percentage,
                         int size_channels,
                         int* total_plays_channels,
                         int* total_times_channels,
                         double* payments_channels)
{
    fout << std::fixed ;
    for ( int i = 0; i < size_channels; i++)
    {
        fout << std::right << std::setw(3)<< i+1 << ")  " << std::left<< codes_chars[i] << codes_ints[i];
        print_spaces(fout, 5, width);
        print_date(fout, dates[i], width);
        fout << std::setprecision(2) << std::setw(width) << ratings[i]
        << std::setw(width) << total_plays_channels[i];
        print_time(fout , total_times_channels[i],width);
        fout << std::right << std::setw(2) ;
        fout << rating_percentage[i] << '%' ;
        print_spaces(fout, 3, width);
        fout<< payments_channels[i]<< std::endl;

    }
}

void print_report(const char* output_file_path,
                  int* dates,
                  int* codes_ints,
                  char* codes_chars,
                  double* ratings,
                  int* rating_percentage,
                  int size_channels,
                  int* labels_code,
                  int* labels_durations,
                  int size_labels,
                  int* total_plays_channels,
                  int* total_times_channels,
                  double* payments_channels,
                  int* total_plays_labels,
                  int* total_times_labels,
                  double label_duration_rate)
{
    std::ofstream fout;
    open_output_file(fout, output_file_path);
    print_title(fout, "PLATAFORMA TP_TIWCH"
                , "TARIFA POR DURACION DE LA ETIQUETAS: ", label_duration_rate);
    print_header_channel(fout, (LINE_WIDTH) / COLUMNS);
    print_info_channels(fout, (LINE_WIDTH) / COLUMNS,
                        dates,
                        codes_ints,
                        codes_chars,
                        ratings,
                        rating_percentage,
                        size_channels,
                        total_plays_channels,
                        total_times_channels,
                        payments_channels);

}
