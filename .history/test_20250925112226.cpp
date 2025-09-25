// C++ program to get the current time and convert it into
// milliseconds

#include <chrono>
#include <iostream>

using namespace std;

int main()
{
    // Get the current time from the system clock
    auto now = chrono::system_clock::now();


    // Convert the current time to time since epoch
    auto duration = now.time_since_epoch();

    // Convert duration to milliseconds
    auto milliseconds
        = chrono::duration_cast<chrono::milliseconds>(
              duration)
              .count();

    // Print the result
    cout << "Current time in milliseconds is: "
         << milliseconds << endl;

    return 0;
}

#include <chrono>
#include <iostream>
#include <iomanip>   // std::put_time
#include <ctime>     // std::localtime

using namespace std;

int main() {
    // Get the current time
    auto now = chrono::system_clock::now();

    // Convert to time_t (seconds since epoch)
    time_t now_time = chrono::system_clock::to_time_t(now);

    // Convert to tm (broken-down time)
    tm local_tm = *localtime(&now_time);

    // Print in format yyyymmddHHMMSS
    cout << put_time(&local_tm, "%Y%m%d%H%M%S") << endl;

    return 0;
}
