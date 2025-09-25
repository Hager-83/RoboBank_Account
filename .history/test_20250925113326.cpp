// C++ program to get the current time and convert it into
// milliseconds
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


#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

long long get_timestamp()
{
    // Get current system time
    auto now = chrono::system_clock::now();

    // Convert to time_t (seconds since epoch)
    time_t now_time = chrono::system_clock::to_time_t(now);

    // Convert to broken-down time (local)
    tm local_tm = *localtime(&now_time);

    // Put formatted time into stringstream
    stringstream ss;
    ss << put_time(&local_tm, "%Y%m%d%H%M%S");

    // Convert string to long long
    long long timestamp;
    ss >> timestamp;

    return timestamp;
}

int main()
{
    long long ts = get_timestamp();
    cout << "Current Timestamp = " << ts << endl;
    return 0;
}

