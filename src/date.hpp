#ifndef DATE_H
#define DATE_H

#include <vector>
#include <string>
#include "exceptions.hpp"

using namespace std;

class Date {
private:
    int day;
    int month;
    int year;
    int day_week = 0;

public:
    Date(int a, int b, int c);
    int get_day();
    int get_month();
    int get_year();
    void valid_date(int a, int b, int c);
    void increment();
    void increment_by_days(int days);
    void increment_month();
    bool isBefore(const Date &other);
    bool equals(const Date &other);
    int get_day_week();
    string get_day_name();
    static vector<Date> getDatesBetween(const Date &start, const Date &end);
    static vector<Date> getMonthsBetween(const Date &start, const Date &end);
    static Date checkStartDay(int start_years, int start_month, int start_day, int day);
    static Date checkEndDate(int end_years, int end_month, int end_day, int day);
};

#endif