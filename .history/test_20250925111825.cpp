// C++ program to get the current time and convert it into
// milliseconds

#include <chrono>
#include <iostream>

using namespace std;

int main()
{
    // Get the current time from the system clock
    auto now = chrono::system_clock::now();
    cout <<"Now = " << now << endl;


    // Convert the current time to time since epoch
    auto duration = now.time_since_epoch();
    cout << "Current time in milliseconds is: "
         << milliseconds << endl;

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