#include "Functions.hpp"

void open_output_file(std::ofstream& fout, const char* file_path)
{
    fout.open(file_path);
    if (not fout.is_open())
    {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& fin, const char* file_path)
{
    fin.open(file_path);
    if (not fin.is_open())
    {
        std::cout << "Error opening file " << file_path << std::endl;
        std::exit(1);
    }
}

char* read_string(std::ifstream& fin, char delimiter)
{
    char buffer[MAX_TEXT];
    char* string;
    fin.getline(buffer, MAX_TEXT, delimiter);
    string = new char[std::strlen(buffer) + 1];
    strcpy(string, buffer);
    return string;
}

void read_data_music_dataset_file(const char* file_path,
                                  char** artists,
                                  char** track_names,
                                  int* durations,
                                  char** genres,
                                  double* danceability,
                                  int& size)
{
    std::ifstream fin;
    open_input_file(fin, file_path);
    while (true)
    {
        // Sisqo,Thong_Song,253733,hiphop-pop-R&B,0.706
        artists[size] = read_string(fin, ',');
        if (fin.eof())
        {
            delete artists[size];
            break;
        }
        track_names[size] = read_string(fin, ',');
        fin >> durations[size];
        fin.get();
        genres[size] = read_string(fin, ',');
        fin >> danceability[size];
        size++;
    }
    fin.close();
}
void print_line(std::ofstream& fout , int width , char c)
{
    for (int i = 0 ; i < width ; i++ ) fout.put(c);
    fout << std::endl;
}
void print_time(std::ofstream& fout ,int time)
{
    fout << std::fixed << std::setprecision(2);
    fout << (double)time/60000 ;
}
void print_text(std::ofstream& fout, const char* text, int width)
{
    fout << std::left << std::setw(width) << text;
}

void print_report(const char* file_path,
                  char** artists,
                  char** track_names,
                  int* durations,
                  char** genres,
                  double* danceability,
                  int size)
{
    std::ofstream fout;
    open_output_file(fout, file_path);
    fout << "RESUME SONGS" << std::endl;
    int width = LINE_WIDTH/COLUMNS;
    print_line(fout, LINE_WIDTH, '=');
    fout << std::left ;
    for (int i = 0 ; i < size ; i++ )
    {
        fout << std::setw(width) << artists[i]
        << std::setw(width) << track_names[i];
        print_time(fout, durations[i]);
        fout <<std::setw(width) << ' ' <<  std::setw(width) << genres[i]
        << std::setw(width) << danceability[i];
        fout << std::endl;
    }

    fout.close();
}
