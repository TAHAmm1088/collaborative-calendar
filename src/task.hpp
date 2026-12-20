#ifndef TASK_H
#define TASK_H

#include "date.hpp"
#include <string>

using namespace std;

class Task {
private:
    Date date;
    int time;
    string title;
    string description;

public:
    Task(Date a, int b, string c, string d = "");
    Date &get_date();
    int &get_time();
    string &get_title();
    string &get_description();
};

#endif