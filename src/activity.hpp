#ifndef ACTIVITY_H
#define ACTIVITY_H

#include "date.hpp"
#include <string>

using namespace std;

class Activity {
public:
    Date date;
    int time;
    string type;
    string title;
    string description;
    string host_name;
    int id;
    int duration;
    string period_type;
    Activity(Date d, int t, string ty, string ti, string desc, int i);
    Activity(Date d, int t, string ty, string ti, string desc, int i, int dur, string p_type = "");
};

#endif