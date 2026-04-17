#include <iostream>
#include <iomanip> 
using namespace std;

class Time {
protected:
    int hours;
    int minutes;
    int seconds;

public:
    Time() {
        hours = 0;
        minutes = 0;
        seconds = 0;
    }

    Time(int h, int m, int s) {
        hours = h;
        minutes = m;
        seconds = s;
    }

    void getTime() const {
        cout << setw(2) << setfill('0') << hours << ":"
             << setw(2) << setfill('0') << minutes << ":"
             << setw(2) << setfill('0') << seconds << endl;
    }

    int getHours() const { return hours; }
    int getMin() const { return minutes; }
    int getSec() const { return seconds; }

    void addTime(const Time& t1, const Time& t2) {
        seconds = t1.seconds + t2.seconds;
        minutes = t1.minutes + t2.minutes;
        hours   = t1.hours + t2.hours;

        if (seconds >= 60) {
            minutes += seconds / 60;
            seconds = seconds % 60;
        }

        if (minutes >= 60) {
            hours += minutes / 60;
            minutes = minutes % 60;
        }
    }
};
int main() {
    Time t1(4, 45, 59), t2(1, 20, 32);
    Time t3;

    t1.getTime(); 
    t2.getTime(); 

    t3.addTime(t1, t2);

    t3.getTime(); 

    return 0;
}