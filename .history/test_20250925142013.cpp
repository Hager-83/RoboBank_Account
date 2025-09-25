/*
#include <chrono>
#include <ctime>
#include <iostream>

using namespace std;

long long get_timestamp()
{
    // Get current system time
    auto now = chrono::system_clock::now();

    // Convert to time_t (seconds since epoch)
    time_t now_time = chrono::system_clock::to_time_t(now);

    // Convert to broken-down time (local)
    tm local_tm = *localtime(&now_time);

    // Build timestamp manually: yyyymmddHHMMSS
    long long timestamp = (long long)(local_tm.tm_year + 1900) * 10000000000LL +
                          (long long)(local_tm.tm_mon + 1) * 100000000LL +
                          (long long)local_tm.tm_mday * 1000000LL +
                          (long long)local_tm.tm_hour * 10000LL +
                          (long long)local_tm.tm_min * 100LL +
                          (long long)local_tm.tm_sec;

    return timestamp;
}

int main()
{
    long long ts = get_timestamp();
    cout << "Current Timestamp = " << ts << endl;
    return 0;
}
*/