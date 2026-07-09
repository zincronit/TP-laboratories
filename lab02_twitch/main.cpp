// name: Samin Eduardo Acevedo Pariona
// code: 20243419
//

#include "Library/Functions.hpp"

int main()
{
    int start_date, end_date;
    double viewer_rate, minute_rate;
    start_date = 20220910;
    end_date = 20230101;
    viewer_rate = 2.57;
    minute_rate = 0.78;
    // std::cout << "Enter the start and end date with the format dd/mm/yyyy: " << std::endl;
    // start_date = read_date();
    // end_date = read_date();
    // std::cout << "Enter rate for number of reproductions and rate for stream duration" << std::endl;
    // std::cin >> minute_rate >> viewer_rate;
    print_report("Report/report.txt", "Data/twitchdataTP.txt", start_date, end_date
                 , viewer_rate, minute_rate);

    return 0;
}
