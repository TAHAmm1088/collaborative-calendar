#ifndef UTILS_H
#define UTILS_H

#include "system.hpp"
#include "event.hpp"
#include <vector>
#include <string>

using namespace std;

vector<Date> holiday_founder(System &system, vector<Date> &dates);
string character_separation(string input);
void order_format(string &username, string &password, vector<string> orders);
bool interference_Date(Date a, Date b, int start_time1, int duration1, int start_time2, int duration2);
bool parseDate(string &dateStr, int &year, int &month, int &day);
void check_space(string &word, int &i, vector<string> &orders);
string space_title(vector<string> &words, int &i);
void event_order_format(vector<string> &orders, int &years, int &month, int &day,
                       int &start_time, int &duration, string &title, string &description);
void normal_interference(System &system, Date a, int start_time, int duration);
void daily_interference(System &system, vector<Date> dates, int start_time, int duration);
void Weekly_interference(System &system, vector<Date> dates, int start_time, int duration);
void monthly_interference(System &system, vector<Date> dates, int start_time, int duration);
vector<string> char_separation(string input);
bool periodice_format(vector<string> &orders, int &start_years, int &start_month, int &start_day,
                     int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
                     string &title, string &description, int &i, vector<string> &week_days);
void add_daily(System &system, vector<string> &orders, int &start_years, int &start_month, int &start_day,
               int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
               string &title, string &description, vector<string> &week_days);
void add_weekly(System &system, vector<string> &orders, int &start_years, int &start_month, int &start_day,
                int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
                string &title, string &description, vector<string> &week_days);
void add_monthly(System &system, vector<string> &orders, int &start_years, int &start_month, int &start_day,
                 int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
                 string &title, string &description, vector<string> &week_days, int day);
void task_format(System &system, vector<string> orders, int &years, int &month, int &day, string &title, string &description, int &time);
int delet_formet(vector<string> orders);
vector<string> comma_separation(string input);
void join_interference(System &system, vector<Date> dates, int start_time, int duration);
void check_format(System &system, vector<string> orders, vector<string> &guests, int &years, int &month, int &day,
                  string &title, string &description, int &end_time, int &start_time);
void check_gust_name(System &system, vector<string> guests, JoinEvent &news);
void check_format_confirm(System &system, vector<string> orders, int &id);
void confirm_for_host(System &system, JoinEvent &current);
bool edit_format(System system, vector<string> orders, int &task_id);
void check_edit(map<int, Task>::iterator it, int &years, int &month, int &day, string title, string description, int &time);
void print_date(Activity a);

#endif