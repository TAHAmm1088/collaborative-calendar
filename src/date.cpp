#include "date.hpp"

using namespace std;

Date::Date(int a, int b, int c) {
    valid_date(a, b, c);
    year = a;
    month = b;
    day = c;
}

int Date::get_day() { return day; }
int Date::get_month() { return month; }
int Date::get_year() { return year; }

void Date::valid_date(int years, int month, int day) {
    if (day > 30 || day <= 0 || month > 12 || month <= 0 || years <= 0) {
        throw BadRequestException();
    }
}

void Date::increment() {
    day++;
    if (day > 30) {
        day = 1;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
}

void Date::increment_by_days(int days) {
    for (int i = 0; i < days; i++) {
        increment();
    }
}

void Date::increment_month() {
    month++;
    if (month > 12) {
        month = 1;
        year++;
    }
}

bool Date::isBefore(const Date &other) {
    if (year != other.year) {
        return year < other.year;
    }
    if (month != other.month) {
        return month < other.month;
    }
    return day < other.day;
}

bool Date::equals(const Date &other) {
    return year == other.year && month == other.month && day == other.day;
}

int Date::get_day_week() {
    int total_days = (year - 1404)*360 + (month - 1)*30 + (day - 1);
    day_week = total_days %7;
    return day_week;
}

string Date::get_day_name() {
    int day_num = get_day_week();
    switch (day_num) {
    case 0: return "Friday";
    case 1: return "Saturday";
    case 2: return "Sunday";
    case 3: return "Monday";
    case 4: return "Tuesday";
    case 5: return "Wednesday";
    case 6: return "Thursday";
    }
    return "";
}

vector<Date> Date::getDatesBetween(const Date &start, const Date &end) {
    vector<Date> dates;
    Date current = start;
    while (current.isBefore(end) || current.equals(end)) {
        dates.push_back(current);
        current.increment();
    }
    return dates;
}

vector<Date> Date::getMonthsBetween(const Date &start, const Date &end) {
    vector<Date> dates;
    Date current = start;
    while (current.isBefore(end) || current.equals(end)) {
        dates.push_back(current);
        current.increment_month();
    }
    return dates;
}

Date Date::checkStartDay(int start_years, int start_month, int start_day, int day) {
    if (day < start_day) {
        if (start_month == 12) {
            return Date(start_years + 1, 1, day);
        } else {
            return Date(start_years, start_month + 1, day);
        }
    } else {
        return Date(start_years, start_month, day);
    }
}

Date Date::checkEndDate(int end_years, int end_month, int end_day, int day) {
    if (day > end_day) {
        if (end_month == 1) {
            return Date(end_years - 1, 12, end_day);
        } else {
            return Date(end_years, end_month - 1, end_day);
        }
    } else {
        return Date(end_years, end_month, end_day);
    }
}