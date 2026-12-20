#include "task.hpp"

using namespace std;

Task::Task(Date a, int b, string c, string d) : date(a), time(b), title(c), description(d) {}

Date &Task::get_date() { return date; }
int &Task::get_time() { return time; }
string &Task::get_title() { return title; }
string &Task::get_description() { return description; }