#include "event.hpp"

using namespace std;

Event::Event(const string &title, const string &description, int start_time, int duration, Date &date)
    : title(title), description(description), start_time(start_time), duration(duration), date(date) {}

string Event::getTitle() const { return title; }
string Event::getDescription() const { return description; }
int Event::getStartTime() const { return start_time; }
int Event::getDuration() const { return duration; }
Date Event::getDate() const { return date; }

JoinEvent::JoinEvent(const string &title, const string &description, int start_time, int duration, Date &date, vector<string> &guests)
    : Event(title, description, start_time, duration, date), guests(guests) {}

int &JoinEvent::get_id() { return id; }
string &JoinEvent::get_host() { return host; }

NormalEvent::NormalEvent(const string &title, const string &description, int start_time, int duration, Date &date)
    : Event(title, description, start_time, duration, date) {}

PeriodicEvent::PeriodicEvent(const string &title, const string &description, int start_time, int duration, Date start_date,
                            Date end_date, const string &type, vector<Date> &dates, int id)
    : Event(title, description, start_time, duration, start_date), end_date(end_date), type(type), dates(dates), id(id) {}

Date PeriodicEvent::getEndDate() const { return end_date; }
string PeriodicEvent::getType() const { return type; }
vector<Date> PeriodicEvent::get_days() const { return dates; }
int &PeriodicEvent::get_id() { return id; }

DailyEvent::DailyEvent(const string &title, const string &description, int start_time, int duration, Date date,
                       Date end_date, vector<Date> &dates, int id)
    : PeriodicEvent(title, description, start_time, duration, date, end_date, "Daily", dates, id) {}

WeeklyEvent::WeeklyEvent(const string &title, const string &description, int start_time, int duration, Date date,
                        Date end_date, const vector<string> &week_days, vector<Date> &dates, int id)
    : PeriodicEvent(title, description, start_time, duration, date, end_date, "Weekly", dates, id), week_days(week_days) {}

vector<string> WeeklyEvent::getWeekDays() const { return week_days; }

MonthlyEvent::MonthlyEvent(const string &title, const string &description, int start_time, int duration, Date date,
                           Date end_date, int day, vector<Date> &dates, int id)
    : PeriodicEvent(title, description, start_time, duration, date, end_date, "Monthly", dates, id), day(day) {}

int MonthlyEvent::getDay() const { return day; }