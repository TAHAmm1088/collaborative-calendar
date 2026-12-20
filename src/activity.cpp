#include "activity.hpp"

using namespace std;

Activity::Activity(Date d, int t, string ty, string ti, string desc, int i)
    : date(d), time(t), type(ty), title(ti), description(desc), id(i), duration(0), period_type("") {}

Activity::Activity(Date d, int t, string ty, string ti, string desc, int i, int dur, string p_type)
    : date(d), time(t), type(ty), title(ti), description(desc), id(i), duration(dur), period_type(p_type) {}