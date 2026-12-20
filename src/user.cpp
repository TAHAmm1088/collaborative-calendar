#include "user.hpp"
#include "constants.hpp"
#include "utils.hpp"
#include <iostream>
#include <algorithm>

using namespace std;

User::User(string a, string b) : username(a), password(b) {}

string User::get_username() { return username; }
string User::get_password() { return password; }
bool &User::get_presense() { return presense; }
map<int, NormalEvent> &User::get_normal() { return normal_event; }
vector<DailyEvent> &User::get_daily() { return daily_event; }
vector<WeeklyEvent> &User::get_weekly() { return weekly_event; }
vector<MonthlyEvent> &User::get_monthly() { return monthly_event; }
map<int, Task> &User::get_task() { return tasks; }
vector<JoinEvent> &User::get_invitations() { return invitations; }
vector<JoinEvent> &User::get_join() { return join; }
int User::get_next_id() { return next_id++; }
int User::get_next_periodic() { return next_periodic_id++; }

vector<Activity> User::collectActivities(Date from, Date to, string filter_type) {
    vector<Activity> activities;
    if (filter_type.empty() || filter_type == EVENT) {
        for (auto &event_pair : get_normal()) {
            NormalEvent &events = event_pair.second;
            Date event_date = events.getDate();
            if ((event_date.isBefore(to) || event_date.equals(to)) &&
                (from.isBefore(event_date) || from.equals(event_date))) {
                activities.emplace_back(
                    event_date, events.getStartTime(), "event", events.getTitle(),
                    events.getDescription(), event_pair.first, events.getDuration()
                );
            }
        }
    }
    if (filter_type.empty() || filter_type == periodic_event) {
        for (auto &daily : get_daily()) {
            for (Date &event_date : daily.get_days()) {
                if ((event_date.isBefore(to) || event_date.equals(to)) &&
                    (from.isBefore(event_date) || from.equals(event_date))) {
                    activities.emplace_back(
                        event_date, daily.getStartTime(), "periodic_event", daily.getTitle(),
                        daily.getDescription(), daily.get_id(), daily.getDuration(), "Daily");
                }
            }
        }
        for (auto &weekly : get_weekly()) {
            for (Date &event_date : weekly.get_days()) {
                if ((event_date.isBefore(to) || event_date.equals(to)) &&
                    (from.isBefore(event_date) || from.equals(event_date))) {
                    activities.emplace_back(
                        event_date, weekly.getStartTime(), "periodic_event", weekly.getTitle(),
                        weekly.getDescription(), weekly.get_id(), weekly.getDuration(), "Weekly");
                }
            }
        }
        for (auto &monthly : get_monthly()) {
            for (Date &event_date : monthly.get_days()) {
                if ((event_date.isBefore(to) || event_date.equals(to)) &&
                    (from.isBefore(event_date) || from.equals(event_date))) {
                    activities.emplace_back(
                        event_date, monthly.getStartTime(), "periodic_event", monthly.getTitle(),
                        monthly.getDescription(), monthly.get_id(), monthly.getDuration(), "Monthly");
                }
            }
        }
    }
    if (filter_type.empty() || filter_type == task) {
        for (auto &task_pair : get_task()) {
            Task &tasks = task_pair.second;
            Date task_date = tasks.get_date();
            if ((task_date.isBefore(to) || task_date.equals(to)) &&
                (from.isBefore(task_date) || from.equals(task_date))) {
                activities.emplace_back(
                    task_date, tasks.get_time(), "task", tasks.get_title(),
                    tasks.get_description(), task_pair.first
                );
            }
        }
    }
    if (filter_type.empty() || filter_type == JOIN_EVENT) {
        vector<JoinEvent>::iterator it = get_join().begin();
        for (; it != get_join().end(); it++) {
            JoinEvent current = *it;
            Date current_date = it->getDate();
            if ((current_date.isBefore(to) || current_date.equals(to)) &&
                (from.isBefore(current_date) || from.equals(current_date))) {
                activities.emplace_back(
                    current_date, current.getStartTime(), "join_event", current.getTitle(),
                    current.getDescription(), current.get_id(), current.getDuration() - current.getStartTime());
                activities.back().host_name = it->get_host();
            }
        }
    }
    return activities;
}


void User::generateReport(Date from, Date to, string filter_type) {
    vector<Activity> activities = collectActivities(from, to, filter_type);
    if (activities.empty()) {
        throw EmptyListException();
    }
    sort(activities.begin(), activities.end(), [](Activity &a, Activity &b) {
        if (a.date.equals(b.date)) {
            if(a.time==b.time){
                if (a.type == "join_event" && b.type != "join_event") return true;
                if (a.type == "periodic_event" && b.type != "periodic_event") return true;
                if (a.type == "event" && b.type == "task") return true;
                return a.id < b.id;
            }
            return a.time<b.time;           
        }
        return a.date.isBefore(b.date);
    });
    for (Activity &act : activities) {
        if (act.type == task) {
            cout << "task \"" << act.title << "\" on ";
            print_date(act);
            cout << " at " << act.time << ": "; 
            if (act.description != "") { cout << "\"" << act.description << "\"" << endl; }
            else { cout << endl; }
        } else if (act.type == EVENT) {
            cout << "event \"" << act.title << "\" on ";
            print_date(act);
            cout<< " from " << act.time<< " for " << act.duration << " hours: ";
            if (act.description != "") { cout << "\"" << act.description << "\"" << endl; }
            else { cout << endl; }
        } else if (act.type == periodic_event) {
            cout << "periodic_event \"" << act.title << "\" on ";
            print_date(act);
            cout<< " from " << act.time<< " for " << act.duration << " hours " << act.period_type << ": ";
            if (act.description != "") { cout << "\"" << act.description << "\"" << endl; }
            else { cout << endl; }
        } else if (act.type == JOIN_EVENT) {
            cout << "join_event \"" << act.title << "\" on ";
            print_date(act);
            cout<< " from " << act.time<< " to " << act.duration + act.time << " hosted by \"" << act.host_name << "\": ";
            if (act.description != "") { cout << "\"" << act.description << "\"" << endl; }
            else { cout << endl; }
        }
    }
}