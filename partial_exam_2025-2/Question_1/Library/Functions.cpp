#include "Functions.hpp"

void open_output_file(std::ofstream& fout, const char* file_path)
{
    fout.open(file_path);
    if (not fout.is_open())
    {
        std::cout << "Error : could not open file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& fin, const char* file_path)
{
    fin.open(file_path);
    if (not fin.is_open())
    {
        std::cout << "Error : could not open file " << file_path << std::endl;
        std::exit(1);
    }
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

void print_spaces(std::ofstream& fout, int extra, int width)
{
    for (int i = 0; i < width - extra; i++) fout.put(' ');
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
        << date / 10000 << std::left << std::setfill(' ');
    print_spaces(fout, 10, width);
}

int read_time(std::ifstream& fin)
{
    int ss, mm, hh;
    char c;
    fin >> hh >> c >> mm >> c >> ss;
    return hh * 3600 + mm * 60 + ss;
}

void print_time(std::ofstream& fout, int time, int width)
{
    fout << std::right << std::setfill('0') << std::setw(2) << time / 3600 << ':'
        << std::setw(2) << (time % 3600) / 60 << ':'
        << std::setw(2) << time % 60 << std::setfill(' ') << std::left;
    print_spaces(fout, 8, width);
}

void ignore_characters(std::ifstream& fin, char delimiter)
{
    char c;
    fin >> std::ws;
    while (fin.get(c) and c != delimiter);
}


void print_title(std::ofstream& fout)
{
    print_line(fout, LINE_WIDTH, '=');
    fout << std::setw((LINE_WIDTH + 26) / 2) << "PLATAFORMA DE STREAMING TP" << std::endl;
    fout << std::setw((LINE_WIDTH + 23) / 2) << "REPRODUCCION DE STREAMS" << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void read_print_name(std::ofstream& fout, std::ifstream& fin, bool to_mayus)
{
    char c;
    fin >> std::ws;
    while (true)
    {
        fin.get(c);
        if (c == '\n' or c == ' ' or fin.eof()) break;
        if (to_mayus)
        {
            if (c >= 'a' and c <= 'z') c -= 32;
            if (c == '_') c = ' ';
        }
        fout.put(c);
    }
}

void find_print_name_categories_file(std::ofstream& fout,
                                     std::ifstream& fin,
                                     int category_code_int,
                                     char category_code_char)
{
    fin.clear();
    fin.seekg(0, std::ios::beg);
    int code_int;
    char code_char;
    while (true)
    {
        //M1000   Just_Chatting
        fin >> code_char;
        if (fin.eof()) break;
        fin >> code_int;
        if (code_char != category_code_char or code_int != category_code_int)
        {
            fin.ignore(80, '\n');
            continue;
        }
        read_print_name(fout, fin, true);
        break;
    }
}

void find_print_name_languages_file(std::ofstream& fout,
                                    std::ifstream& fin,
                                    int language_code)
{
    fin.clear();
    fin.seekg(0, std::ios::beg);
    int code;
    while (true)
    {
        // 1005   English
        fin >> code;
        if (fin.eof()) break;
        if (code != language_code)
        {
            fin.ignore(40, '\n');
            continue;
        }
        read_print_name(fout, fin, false);
        break;
    }
}

void print_header_dynamic_part(std::ofstream& fout, char code_char, int code_int, int& i)
{
    int width = LINE_WIDTH / COLUMNS;
    fout << std::right << "  " << std::setfill('0') << std::setw(2) << i << ")" << std::setfill(' ');
    fout << "  CHANNEL: " << code_char << code_int << std::endl;
    fout << std::setw(7) << " " << "REPRODUCCIONES" << std::endl;
    fout << std::setw(7) << "No.";
    print_text(fout, "  DATE", width);
    print_text(fout, "  START", width);
    print_text(fout, "  END", width);
    print_text(fout, "QUALITY RATING", width);
    print_text(fout, "DROP-OFF RATE", width);
    fout << std::endl;
    i++;
}

void print_dynamic_part(std::ofstream& fout,
                        int date,
                        int start_time,
                        int end_time,
                        double rating,
                        double drop_off,
                        int& j)
{
    int width = LINE_WIDTH / COLUMNS;
    fout << std::setw(3) << " " << std::setfill('0') << std::right << std::setw(2) << j << ")";
    fout << std::setfill(' ') << std::setw(3) << " ";
    print_date(fout, date, width);
    print_time(fout, start_time, width);
    print_time(fout, end_time, width);
    fout << std::setw(width) << rating << drop_off * 100 << "%" << std::endl;
    j++;
}

void read_print_reproductions(std::ofstream& fout,
                              std::ifstream& fin,
                              int stream_code,
                              int duration,
                              bool& find,
                              int& i,
                              int& j,
                              int code_int,
                              char code_char,
                              double& avg_rating,
                              double& avg_drop_off)
{
    int code = 0, date = 0, start_time = 0, end_time = 0;
    double rating, drop_off;
    char  c;
    while (true)
    {
        //  738184    1/9/2025    15:13:35    3.38    0.628
        fin.get(c);
        if (c == '\n' or fin.eof()) break;
        fin >> code;
        if (code != stream_code)
        {
            date = read_date(fin);
            start_time = read_time(fin);
            fin >> rating >> drop_off;
            continue;
        }
        if (not find)
        {
            print_header_dynamic_part(fout, code_char, code_int, i);
            find = true;
        }
        date = read_date(fin);
        start_time = read_time(fin);
        end_time = start_time + duration;
        if (end_time > 24 * 3600) end_time -= 24 * 3600;
        fin >> rating >> drop_off;
        print_dynamic_part(fout,
                           date,
                           start_time,
                           end_time,
                           rating,
                           drop_off,
                           j);
        avg_rating += rating;
        avg_drop_off += drop_off;

    }
}


void read_join_data_channels_file(std::ofstream& fout,
                                  std::ifstream& fin,
                                  int stream_code,
                                  int duration)
{
    fin.clear();
    fin.seekg(0, std::ios::beg);
    int  code_int, i = 1, j;
    char code_char;
    bool find;
    double avg_rating = 0.0, avg_drop_off = 0.0;

    while (true)
    {
        // 1/10/2022    A1911    AdmiralBulldog
        ignore_characters(fin, ' ');
        if (fin.eof()) break;
        fin >> code_char >> code_int;
        ignore_characters(fin, ' ');
        fout << std::fixed << std::setprecision(2);
        find = false;
        j = 1;
        read_print_reproductions(fout,
                                 fin,
                                 stream_code,
                                 duration,
                                 find,
                                 i,
                                 j,
                                 code_int,
                                 code_char,
                                 avg_rating,
                                 avg_drop_off);
        if (find)
        {
            fout << "\n   TOTAL TIEMPO REPRODUCCIONES: ";
            print_time(fout , i*duration, 40);
            fout << std::endl;
            fout <<  "   PROMEDIO DE RATING: " << avg_rating/i << std::endl;
            fout <<  "   PROMEDIO TADA DROP-OFF: " << (avg_drop_off/i)*100 <<'%'<<std::endl;
            print_line(fout, LINE_WIDTH, '-');
        }
    }
}

void read_join_data(std::ofstream& fout,
                    std::ifstream& fin_streams,
                    std::ifstream& fin_categories,
                    std::ifstream& fin_languages,
                    std::ifstream& fin_channels)
{
    int stream_code = 0, language_code = 0, category_code_int, duration;
    char category_code_char;
    while (true)
    {
        // 803100    1:22:25    4003    C1072
        fin_streams >> stream_code;
        if (fin_streams.eof()) break;
        duration = read_time(fin_streams);
        fin_streams >> language_code >> category_code_char >> category_code_int;
        fout << "STREAM: " << stream_code << std::setw(5) << " " << "CATEGORY: "
            << category_code_char << category_code_int << " - ";
        find_print_name_categories_file(fout,
                                        fin_categories,
                                        category_code_int,
                                        category_code_char);
        fout << std::setw(10) << " " << "LANGUAGE: " << language_code << " - ";
        find_print_name_languages_file(fout,
                                       fin_languages,
                                       language_code);
        fout << std::setw(10) << " " << "DURATION: ";
        print_time(fout, duration, LINE_WIDTH / COLUMNS);
        fout << std::endl;
        print_line(fout, LINE_WIDTH, '=');
        read_join_data_channels_file(fout,
                                     fin_channels,
                                     stream_code,
                                     duration);
    }
}

void print_report(const char* output_path,
                  const char* streams_path,
                  const char* categories_path,
                  const char* languages_path,
                  const char* channels_path)
{
    std::ofstream fout;
    std::ifstream fin_streams, fin_categories, fin_languages, fin_channels;
    open_output_file(fout, output_path);
    open_input_file(fin_streams, streams_path);
    open_input_file(fin_categories, categories_path);
    open_input_file(fin_languages, languages_path);
    open_input_file(fin_channels, channels_path);
    print_title(fout);
    read_join_data(fout,
                   fin_streams,
                   fin_categories,
                   fin_languages,
                   fin_channels);

    fout.close();
    fin_streams.close();
    fin_categories.close();
    fin_languages.close();
    fin_channels.close();
}
