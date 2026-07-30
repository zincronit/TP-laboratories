#include "Library/Functions.hpp"

int main()
{
    // Stream.txt
    int codes_streams[MAX_STREAMS]{};
    int durations_streams[MAX_STREAMS]{};
    int languages_streams[MAX_STREAMS]{};
    char codes_char_categories[MAX_STREAMS]{};
    int codes_int_categories[MAX_STREAMS]{};
    int size_streams = 0;

    read_streams_file("Data/Stream.txt",
                      codes_streams,
                      durations_streams,
                      languages_streams,
                      codes_char_categories,
                      codes_int_categories,
                      size_streams);

    print_data_streams_file("Reports/report_arrays_steam_file.txt",
                            codes_streams,
                            durations_streams,
                            languages_streams,
                            codes_char_categories,
                            codes_int_categories,
                            size_streams);

    int old_date[MAX_STREAMS]{};
    int new_date[MAX_STREAMS]{};
    double avg_rating[MAX_STREAMS]{};
    double avg_drop_off[MAX_STREAMS]{};
    int number_plays[MAX_STREAMS]{};

    read_date_channels_file("Data/Channels.txt",
                            codes_streams,
                            old_date,
                            new_date,
                            avg_rating,
                            avg_drop_off,
                            number_plays,
                            size_streams);

    print_report("Reports/report.txt",
                 codes_streams,
                 durations_streams,
                 languages_streams,
                 codes_char_categories,
                 codes_int_categories,
                 size_streams,
                 old_date,
                 new_date,
                 avg_rating,
                 avg_drop_off,
                 number_plays,
                 false,
                 true);

    selection_sort(codes_streams,
                   durations_streams,
                   languages_streams,
                   codes_char_categories,
                   codes_int_categories,
                   size_streams,
                   old_date,
                   new_date,
                   avg_rating,
                   avg_drop_off,
                   number_plays);

    print_report("Reports/report_sort.txt",
                 codes_streams,
                 durations_streams,
                 languages_streams,
                 codes_char_categories,
                 codes_int_categories,
                 size_streams,
                 old_date,
                 new_date,
                 avg_rating,
                 avg_drop_off,
                 number_plays,
                 true,
                 false);



    return 0;
}
