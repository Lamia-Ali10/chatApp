#pragma once
#include <string>
using namespace std;
class Status {
private:
    string datesent;
    string timesent;
    string statusType;

public:
    Status() = default;
    Status(const string& date, const string& time, const string& type)
        : datesent(date), timesent(time), statusType(type) {}

    const string& getDateSent() const {
        return datesent;
    }
    const string& getTimeSent() const {
        return timesent;
    }
    const string& getStatusType() const {
        return statusType;
    }

    void setDateSent(const string& date) {
        datesent = date;
    }
    void setTimeSent(const string& time) {
        timesent = time;
    }
    void setStatusType(const string& type) {
        statusType = type;
    }
};

