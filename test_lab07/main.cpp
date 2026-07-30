//
// Created by zincronit on 6/7/26.
//

#include "Library/Functions.hpp"

int main()
{
    char* artists[MAX_MUSIC]{};
    char* track_names[MAX_MUSIC]{};
    int durations[MAX_MUSIC]{};
    char* genres[MAX_MUSIC]{};
    double danceability[MAX_MUSIC]{};
    int size = 0;

    read_data_music_dataset_file("Data/music_dataset_2.csv",
                                 artists,
                                 track_names,
                                 durations,
                                 genres,
                                 danceability,
                                 size);

    print_report("Reports/report.txt",
                 artists,
                 track_names,
                 durations,
                 genres,
                 danceability,
                 size);


    return 0;
}
