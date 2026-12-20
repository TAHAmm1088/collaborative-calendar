#ifndef USER_H
#define USER_H

#include "event.hpp"
#include "task.hpp"
#include "activity.hpp"
#include <map>
#include <vector>
#include <string>

using namespace std;

class User {
private:
    string username;
    string password;
    bool presense = false;
    map<int, NormalEvent> normal_event;
    map<int, PeriodicEvent> periodic_events;
    vector<DailyEvent> daily_event;
    vector<WeeklyEvent> weekly_event;
    vector<MonthlyEvent> monthly_event;
    vector<JoinEvent> invitations;
    vector<JoinEvent> join;
    map<int, Task> tasks;
    int next_id = 0;
    int next_periodic_id = 0;

public:
    User(string a, string b);
    string get_username();
    string get_password();
    bool &get_presense();
    map<int, NormalEvent> &get_normal();
    vector<DailyEvent> &get_daily();
    vector<WeeklyEvent> &get_weekly();
    vector<MonthlyEvent> &get_monthly();
    map<int, Task> &get_task();
    vector<JoinEvent> &get_invitations();
    vector<JoinEvent> &get_join();
    int get_next_id();
    int get_next_periodic();
    vector<Activity> collectActivities(Date from, Date to, string filter_type = "");
    void generateReport(Date from, Date to, string filter_type = "");
};

#endif