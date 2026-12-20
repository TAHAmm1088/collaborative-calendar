#ifndef EVENT_H
#define EVENT_H

#include "date.hpp"
#include <string>
#include <vector>

using namespace std;

class Event {
protected:
    string title;
    string description;
    int start_time;
    int duration;
    Date date;

public:
    Event(const string &title, const string &description, int start_time, int duration, Date &date);
    string getTitle() const;
    string getDescription() const;
    int getStartTime() const;
    int getDuration() const;
    Date getDate() const;
};

class JoinEvent : public Event {
private:
    string host;
    vector<string> guests;
    int id;

public:
    JoinEvent(const string &title, const string &description, int start_time, int duration, Date &date, vector<string> &guests);
    int &get_id();
    string &get_host();
};

class NormalEvent : public Event {
public:
    NormalEvent(const string &title, const string &description, int start_time, int duration, Date &date);
};

class PeriodicEvent : public Event {
protected:
    Date end_date;
    string type;
    vector<Date> dates;
    int id;

public:
    PeriodicEvent(const string &title, const string &description, int start_time, int duration, Date start_date,
                  Date end_date, const string &type, vector<Date> &dates, int id);
    Date getEndDate() const;
    string getType() const;
    vector<Date> get_days() const;
    int &get_id();
};

class DailyEvent : public PeriodicEvent {
public:
    DailyEvent(const string &title, const string &description, int start_time, int duration, Date date,
               Date end_date, vector<Date> &dates, int id);
};

class WeeklyEvent : public PeriodicEvent {
private:
    vector<string> week_days;

public:
    WeeklyEvent(const string &title, const string &description, int start_time, int duration, Date date,
                Date end_date, const vector<string> &week_days, vector<Date> &dates, int id);
    vector<string> getWeekDays() const;
};

class MonthlyEvent : public PeriodicEvent {
private:
    int day;

public:
    MonthlyEvent(const string &title, const string &description, int start_time, int duration, Date date,
                 Date end_date, int day, vector<Date> &dates, int id);
    int getDay() const;
};

#endif