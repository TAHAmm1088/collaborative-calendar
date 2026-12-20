#ifndef SYSTEM_H
#define SYSTEM_H

#include "user.hpp"
#include "date.hpp"
#include <vector>
#include <string>

using namespace std;

class System {
private:
    vector<Date> holiday_date;
    vector<User> person;
    int join_id = 1;

public:
    vector<Date> &get_holiday();
    vector<User> &get_user();
    int get_join_id();
    void receiveFile(string &file_path);
    bool loginPerson();
    void signUp(vector<string> orders);
    void login(vector<string> orders);
    bool logout(vector<string> orders);
    void addEvent(vector<string> orders);
    void addPeriodicEvent(vector<string> orders);
    void addTask(vector<string> orders);
    void deleteTask(vector<string> orders);
    void addJoinEvent(vector<string> &orders);
    void confirmJoinEvent(vector<string> orders);
    void rejectJoinEvent(vector<string> orders);
    void handleReportCommand(vector<string> orders);
    void viewInvitation(vector<string> &orders);
    void receiveCommand();
    void editTask(vector<string> orders);
};

#endif