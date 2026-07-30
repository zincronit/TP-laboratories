#include "Library/Functions.hpp"

int main()
{
    // STREAMS.TXT
    int stream_codes[MAX_STREAMS]{};
    int stream_durations[MAX_STREAMS]{};
    int language_codes[MAX_STREAMS]{};
    char char_codes[MAX_STREAMS]{};
    int int_codes[MAX_STREAMS]{};
    int size = 0;


    read_data_stream_file("Data/Streams.txt",
                          stream_codes,
                          stream_durations,
                          language_codes,
                          char_codes,
                          int_codes,
                          size);
    print_arrays_stream("Report/report_arrays_stream.txt",
                        stream_codes,
                        stream_durations,
                        language_codes,
                        char_codes,
                        int_codes,
                        size);

    // CHANNELS.TXT
    int oldest_streams[MAX_STREAMS]{};
    int newest_streams[MAX_STREAMS]{};
    double avg_rating[MAX_STREAMS]{};
    double avg_drop_off[MAX_STREAMS]{};
    int reproduction_counts[MAX_STREAMS]{};

    read_join_data_channels_file("Data/Channels.txt",
                                 stream_codes,
                                 size,
                                 oldest_streams,
                                 newest_streams,
                                 avg_rating,
                                 avg_drop_off,
                                 reproduction_counts);

    // duration
    int shortest_stream_duration = 0;
    int longest_stream_duration = 0;
    int max_stream_duration_code = 0;
    int min_stream_duration_code = 0;

    find_max_min_duration(shortest_stream_duration,
                          longest_stream_duration,
                          max_stream_duration_code,
                          min_stream_duration_code,
                          stream_codes,
                          stream_durations,
                          size);

    print_report("Report/report.txt",
                 stream_codes,
                 stream_durations,
                 language_codes,
                 char_codes,
                 int_codes,
                 size,
                 oldest_streams,
                 newest_streams,
                 avg_rating,
                 avg_drop_off,
                 reproduction_counts,
                 false,
                 false,
                 shortest_stream_duration,
                 longest_stream_duration,
                 max_stream_duration_code,
                 min_stream_duration_code);

    bubble_sort(stream_codes,
                stream_durations,
                language_codes,
                char_codes,
                int_codes,
                size,
                oldest_streams,
                newest_streams,
                avg_rating,
                avg_drop_off,
                reproduction_counts);

    print_report("Report/sort_report.txt",
                 stream_codes,
                 stream_durations,
                 language_codes,
                 char_codes,
                 int_codes,
                 size,
                 oldest_streams,
                 newest_streams,
                 avg_rating,
                 avg_drop_off,
                 reproduction_counts,
                 true,
                 true,
                 shortest_stream_duration,
                 longest_stream_duration,
                 max_stream_duration_code,
                 min_stream_duration_code);


    return 0;
}
