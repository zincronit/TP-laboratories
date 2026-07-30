#include "Library/Functions.hpp"


int main()
{
    double label_duration_rate = 0.78;
    // std::cout << "Enter the rate " << std::endl;
    // std::cin >> label_duration_rate

    // Channels.txt
    int dates[MAX_CHANNELS]{};
    int codes_ints[MAX_CHANNELS]{};
    char codes_chars[MAX_CHANNELS]{};
    double ratings[MAX_CHANNELS]{};
    int rating_percentage[MAX_CHANNELS]{};
    int size_channels = 0;


    // Labels.txt
    int labels_code[MAX_LABELS]{};
    int labels_durations[MAX_LABELS]{};
    int size_labels = 0;

    int total_plays_channels[MAX_CHANNELS]{};
    int total_times_channels[MAX_CHANNELS]{};
    double payments_channels[MAX_CHANNELS]{};

    int total_plays_labels[MAX_LABELS]{};
    int total_times_labels[MAX_LABELS]{};

    read_data_channels_file("Data/Channels.txt",
                            dates,
                            codes_ints,
                            codes_chars,
                            ratings,
                            rating_percentage,
                            size_channels);

    read_data_labels_file("Data/Labels.txt",
                          labels_code,
                          labels_durations,
                          size_labels);

    verify_arrays_channels_file("Report/report_channels.txt",
                                dates,
                                codes_ints,
                                codes_chars,
                                ratings,
                                size_channels);
    verify_arrays_labels_file("Report/report_labels.txt",
                              labels_code,
                              labels_durations,
                              size_labels);

    join_data("Data/Reproductions_of_labels.txt",
              codes_ints,
              codes_chars,
              ratings,
              rating_percentage,
              size_channels,
              labels_code,
              labels_durations,
              size_labels,
              total_plays_channels,
              total_times_channels,
              payments_channels,
              total_plays_labels,
              total_times_labels,
              label_duration_rate);

    print_report("Report/report.txt",
                 dates,
                 codes_ints,
                 codes_chars,
                 ratings,
                 rating_percentage,
                 size_channels,
                 labels_code,
                 labels_durations,
                 size_labels,
                 total_plays_channels,
                 total_times_channels,
                 payments_channels,
                 total_plays_labels,
                 total_times_labels,
                 label_duration_rate);
        return 0;
    }