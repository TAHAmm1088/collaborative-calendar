#include "utils.hpp"
#include "constants.hpp"
#include <sstream>
#include <algorithm>
#include <iostream>

using namespace std;

vector<Date> holiday_founder(System &system, vector<Date> &dates) {
    vector<Date>::iterator it = system.get_holiday().begin();
    for (; it != system.get_holiday().end(); ++it) {
        vector<Date>::iterator it_2 = dates.begin();
        while (it_2 != dates.end()) {
            if (it->equals(*it_2)) {
                it_2 = dates.erase(it_2);
            } else {
                ++it_2;
            }
        }
    }
    return dates;
}

string character_separation(string input) {
    if (input.size() >= 2 && input.front() == '"' && input.back() == '"') {
        string withoutQuotes = input.substr(1, input.size() - 2);
        return withoutQuotes;
    } else {
        throw BadRequestException();
    }
}

void order_format(string &username, string &password, vector<string> orders) {
    int a = 0, b = 0;
    if (orders.size() != 7) {
        throw BadRequestException();
    }
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    for (int i = 3; i < orders.size(); i++) {
        if (orders[i] == USERNAME) {
            username = character_separation(orders[i + 1]);
            a++;
            i = i + 1;
            continue;
        } else if (orders[i] == PASSWORD) {
            password = character_separation(orders[i + 1]);
            b++;
            i = i + 1;
            continue;
        } else {
            throw BadRequestException();
        }
    }
    if (a != 1 || b != 1) {
        throw BadRequestException();
    }
}

bool interference_Date(Date a, Date b, int start_time1, int duration1, int start_time2, int duration2) {
    if (a.get_day() != b.get_day() || a.get_month() != b.get_month() || a.get_year() != b.get_year()) {
        return false;
    }
    int end_time1 = start_time1 + duration1;
    int end_time2 = start_time2 + duration2;
    if (start_time1 < end_time2 && end_time1 > start_time2) {
        return true;
    }
    return false;
}

bool parseDate(string &dateStr, int &year, int &month, int &day) {
    char separator1, separator2;
    stringstream ss(dateStr);
    if (ss >> year >> separator1 >> month >> separator2 >> day && separator1 == '/' && separator2 == '/') {
        return true;
    }
    throw BadRequestException();
}

void check_space(string &word, int &i, vector<string> &orders) {
    word = "";
    i++;
    while (i < orders.size() && orders[i] != "description" && orders[i] != "date" && orders[i] != "start_time" &&
           orders[i] != "duration" && orders[i] != "start_date" && orders[i] != "end_date" &&
           orders[i] != "week_days" && orders[i] != "day" && orders[i] != "time") {
        if (!word.empty()) {
            word += " ";
        }
        word += orders[i];
        i++;
    }
}

string space_title(vector<string> &words, int &i) {
    string result;
    if (i + 1 >= words.size()) {
        cout << "khar" << endl;
        throw BadRequestException();
    }
    i++;
    while (i < words.size()) {
        if (words[i] == "start_time" || words[i] == "duration" ||
            words[i] == "start_date" || words[i] == "end_date" ||
            words[i] == "type" || words[i] == "week_days" || words[i] == "day" ||
            words[i] == "description" || words[i] == "title" || words[i] == "guests" ||
            words[i] == "end_time") {
            break;
        }
        if (!result.empty()) {
            result += " ";
        }
        result += words[i];
        i++;
    }
    i--;
    if (result.front() == '"' && result.back() == '"') {
        result = result.substr(1, result.size() - 2);
    }
    return result;
}

void event_order_format(vector<string> &orders, int &years, int &month, int &day,
                       int &start_time, int &duration, string &title, string &description) {
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    for (int i = 3; i < orders.size(); i++) {
        if (orders[i] == "date") {
            parseDate(orders[i + 1], years, month, day);
            a++;
            i = i + 1;

continue;
        } else if (orders[i] == "start_time") {
            start_time = stoi(orders[i + 1]);
            b++;
            i = i + 1;
            continue;
        } else if (orders[i] == "duration") {
            duration = stoi(orders[i + 1]);
            if (duration <= 0) {
                throw BadRequestException();
            }
            c++;
            i = i + 1;
            continue;
        } else if (orders[i] == "title") {
            title = space_title(orders, i);
            d++;
            continue;
        } else if (orders[i] == "description") {
            description = space_title(orders, i);
            e++;
            continue;
        } else {
            throw BadRequestException();
        }
    }
    if (a != 1 || b != 1 || c != 1) {
        throw BadRequestException();
    }
}

void normal_interference(System &system, Date a, int start_time, int duration) {
    vector<User>::iterator it_2 = system.get_user().begin();
    for (; it_2 != system.get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            map<int, NormalEvent>::iterator it = it_2->get_normal().begin();
            for (; it != it_2->get_normal().end(); it++) {
                if (interference_Date(a, it->second.getDate(), start_time, duration, it->second.getStartTime(), it->second.getDuration())) {
                    throw OverlapException();
                }
            }
            break;
        }
    }
}

void daily_interference(System &system, vector<Date> dates, int start_time, int duration) {
    vector<User>::iterator it_2 = system.get_user().begin();
    for (; it_2 != system.get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            vector<DailyEvent>::iterator it = it_2->get_daily().begin();
            for (; it != it_2->get_daily().end(); it++) {
                for (const Date &existing_date : it->get_days()) {
                    for (const Date &new_date : dates) {
                        if (interference_Date(new_date, existing_date, start_time, duration, it->getStartTime(), it->getDuration())) {
                            throw OverlapException();
                        }
                    }
                }
            }
            break;
        }
    }
}

void Weekly_interference(System &system, vector<Date> dates, int start_time, int duration) {
    vector<User>::iterator it_2 = system.get_user().begin();
    for (; it_2 != system.get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            vector<WeeklyEvent>::iterator it = it_2->get_weekly().begin();
            for (; it != it_2->get_weekly().end(); it++) {
                for (const Date &existing_date : it->get_days()) {
                    for (const Date &new_date : dates) {
                        if (interference_Date(new_date, existing_date, start_time, duration, it->getStartTime(), it->getDuration())) {
                            throw OverlapException();
                        }
                    }
                }
            }
            break;
        }
    }
}

void monthly_interference(System &system, vector<Date> dates, int start_time, int duration) {
    vector<User>::iterator it_2 = system.get_user().begin();
    for (; it_2 != system.get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            vector<MonthlyEvent>::iterator it = it_2->get_monthly().begin();
            for (; it != it_2->get_monthly().end(); it++) {
                for (const Date &existing_date : it->get_days()) {
                    for (const Date &new_date : dates) {
                        if (interference_Date(new_date, existing_date, start_time, duration, it->getStartTime(), it->getDuration())) {
                            throw OverlapException();
                        }
                    }
                }
            }
            break;
        }
    }
}

vector<string> char_separation(string input) {
    vector<string> week_days;
    string day;
    istringstream ss(input);
    while (getline(ss, day, ',')) {
        if (day != "Friday" && day != "Saturday" && day != "Sunday" && day != "Monday" &&
            day != "Tuesday" && day != "Wednesday" && day != "Thursday") {
            throw BadRequestException();
        }
        day.erase(day.begin(), find_if(day.begin(), day.end(), [](int ch) { return !isspace(ch); }));
        day.erase(find_if(day.rbegin(), day.rend(), [](int ch) { return !isspace(ch); }).base(), day.end());
        if (!day.empty()) {
            week_days.push_back(day);
        }
    }
    return week_days;
}

bool periodice_format(vector<string> &orders, int &start_years, int &start_month, int &start_day,
                     int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
                     string &title, string &description, int &i, vector<string> &week_days) {
    if (orders[i] == "start_date") {
        parseDate(orders[i + 1], start_years, start_month, start_day);
        i++;
        return true;
    } else if (orders[i] == "end_date") {
        parseDate(orders[i + 1], end_years, end_month, end_day);
        i++;
        return true;
    } else if (orders[i] == "start_time") {
        start_time = stoi(orders[i + 1]);
        i++;
        return true;
    } else if (orders[i] == "duration") {
        duration = stoi(orders[i + 1]);
        if (duration <= 0) {
            throw BadRequestException();
        }
        i++;
        return true;
    } else if (orders[i] == "type") {
        if (orders[i + 1] != "Daily" && orders[i + 1] != "Weekly" && orders[i + 1] != "Monthly") {
            throw BadRequestException();
        }
        i++;
        return true;
    } else if (orders[i] == "title") {
        title = space_title(orders, i);
        return true;
    } else if (orders[i] == "description") {
        description = space_title(orders, i);
        return true;
    } else if (orders[i] == "week_days") {
        week_days = char_separation(orders[i + 1]);
        i++;
        return true;
    } else if (orders[i] == "day") {
        i++;
        return true;
    } else {
        throw BadRequestException();
    }
}

void add_daily(System &system, vector<string> &orders, int &start_years, int &start_month, int &start_day,
               int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
               string &title, string &description, vector<string> &week_days) {
    for (int i = 3; i < orders.size(); i++) {
        if (!periodice_format(orders, start_years, start_month, start_day, end_years, end_month,
                             end_day, start_time, duration, title, description, i, week_days)) {
            continue;
        }
    }
    Date a(start_years, start_month, start_day);
    Date b(end_years, end_month, end_day);
    if (a.isBefore(b) || a.equals(b)) {
        vector<Date> dates = Date::getDatesBetween(a, b);
        int size = dates.size();
        join_interference(system, dates, start_time, duration);
        daily_interference(system, dates, start_time, duration);
        Weekly_interference(system, dates, start_time, duration);
        monthly_interference(system, dates, start_time, duration);
        dates = holiday_founder(system, dates);
        vector<User>::iterator it_2 = system.get_user().begin();
        int new_id = it_2->get_next_periodic();
        DailyEvent news(title, description, start_time, duration, a, b, dates, new_id);
        for (; it_2 != system.get_user().end(); it_2++) {
            if (it_2->get_presense() == true) {
                it_2->get_daily().push_back(news);
                break;
            }
        }
        if (dates.size() < size) {
            throw HolidayFoundException();
        }
    } else {
        throw BadRequestException();
    }
}

void add_weekly(System &system, vector<string> &orders, int &start_years, int &start_month, int &start_day,
                int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
                string &title, string &description, vector<string> &week_days) {
    if (orders.size() < 17) {
        throw BadRequestException();
    }
    for (int i = 3; i < orders.size(); i++) {
        if (

orders[i] == "week_days") {
            week_days = char_separation(orders[i + 1]);
            i++;
            continue;
        }
        periodice_format(orders, start_years, start_month, start_day, end_years, end_month,
                         end_day, start_time, duration, title, description, i, week_days);
    }
    vector<string> days = {"Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday"};
    vector<int> target_days;
    for (const string &day : week_days) {
        auto it = find(days.begin(), days.end(), day);
        if (it != days.end()) {
            target_days.push_back(distance(days.begin(), it));
        } else {
            throw BadRequestException();
        }
    }
    Date start(start_years, start_month, start_day);
    Date end(end_years, end_month, end_day);
    vector<Date> dates;
    for (int target_day : target_days) {
        Date current = start;
        int current_day_week = current.get_day_week();
        int days_to_add = (target_day - current_day_week + 7) %7;
        current.increment_by_days(days_to_add);
        while (current.isBefore(end) || current.equals(end)) {
            dates.push_back(current);
            current.increment_by_days(7);
        }
    }
    sort(dates.begin(), dates.end(), [](Date &a, Date &b) { return a.isBefore(b); });
    join_interference(system, dates, start_time, duration);
    daily_interference(system, dates, start_time, duration);
    Weekly_interference(system, dates, start_time, duration);
    monthly_interference(system, dates, start_time, duration);
    int size = dates.size();
    dates = holiday_founder(system, dates);
    vector<User>::iterator it = system.get_user().begin();
    int new_id = it->get_next_periodic();
    for (; it != system.get_user().end(); ++it) {
        if (it->get_presense()) {
            WeeklyEvent new_event(title, description, start_time, duration, start, end, week_days, dates, new_id);
            it->get_weekly().push_back(new_event);
            break;
        }
    }
    if (dates.size() < size) {
        throw HolidayFoundException();
    }
}

void add_monthly(System &system, vector<string> &orders, int &start_years, int &start_month, int &start_day,
                 int &end_years, int &end_month, int &end_day, int &start_time, int &duration,
                 string &title, string &description, vector<string> &week_days, int day) {
    if (orders.size() < 17) {
        throw BadRequestException();
    }
    for (int i = 3; i < orders.size(); i++) {
        if (orders[i] == "day") {
            day = stoi(orders[i + 1]);
            i++;
            continue;
        }
        periodice_format(orders, start_years, start_month, start_day, end_years, end_month,
                         end_day, start_time, duration, title, description, i, week_days);
    }
    Date start(start_years, start_month, start_day);
    Date end(end_years, end_month, end_day);
    Date a = Date::checkStartDay(start_years, start_month, start_day, day);
    Date b = Date::checkEndDate(end_years, end_month, end_day, day);
    vector<Date> dates = Date::getMonthsBetween(a, b);
    join_interference(system, dates, start_time, duration);
    daily_interference(system, dates, start_time, duration);
    Weekly_interference(system, dates, start_time, duration);
    monthly_interference(system, dates, start_time, duration);
    int size = dates.size();
    dates = holiday_founder(system, dates);
    vector<User>::iterator it_2 = system.get_user().begin();
    int new_id = it_2->get_next_periodic();
    MonthlyEvent news(title, description, start_time, duration, start, end, day, dates, new_id);
    for (; it_2 != system.get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            it_2->get_monthly().push_back(news);
            break;
        }
    }
    if (dates.size() < size) {
        throw HolidayFoundException();
    }
}

void task_format(System &system, vector<string> orders, int &years, int &month, int &day, string &title, string &description, int &time) {
    int a = 0, b = 0, c = 0;
    for (int i = 3; i < orders.size(); i++) {
        if (orders[i] == "date") {
            parseDate(orders[i + 1], years, month, day);
            a++;
            i = i + 1;
            continue;
        } else if (orders[i] == "time") {
            time = stoi(orders[i + 1]);
            a++;
            i++;
            continue;
        } else if (orders[i] == "title") {
            title = space_title(orders, i);
            b++;
            continue;
        } else if (orders[i] == "description") {
            description = space_title(orders, i);
            c++;
            continue;
        } else if (orders[i] == "task_id") {
            i++;
            continue;
        } else {
            throw BadRequestException();
        }
    }
    if (a < 1 || b != 1) {
        throw BadRequestException();
    }
}

int delet_formet(vector<string> orders) {
    int task_id;
    if (orders.size() < 5) {
        throw BadRequestException();
    }
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    if (orders[3] == "task_id") {
        task_id = stoi(orders[4]);
        return task_id;
    } else {
        throw BadRequestException();
    }
}

vector<string> comma_separation(string input) {
    vector<string> guests;
    istringstream ss(input);
    string name;
    while (getline(ss, name, ',')) {
        guests.push_back(name);
    }
    return guests;
}

void join_interference(System &system, vector<Date> dates, int start_time, int duration) {
    vector<User>::iterator it_2 = system.get_user().begin();
    for (; it_2 != system.get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            vector<JoinEvent>::iterator it = it_2->get_join().begin();
            for (; it != it_2->get_join().end(); it++) {
                vector<Date>::iterator it_3 = dates.begin();
                for (; it_3 != dates.end(); it_3++) {
                    if (interference_Date(it->getDate(), *it_3, it->getStartTime(), it->getDuration() - it->getStartTime(), start_time, duration)) {
                        throw OverlapException();
                    }
                }
            }
            break;
        }
    }
}

void check_format(System &system, vector<string> orders, vector<string> &guests, int &years, int &month, int &day,
                  string &title, string &description, int &end_time, int &start_time) {
    int a = 0, b = 0, c = 0, d = 0, e = 0, f = 0;
    for (int i = 3; i < orders.size(); i++) {
        if (orders[i] == "guests") {
            string a = character_separation(orders[i + 1]);
            guests = comma_separation(a);
            f++;
            i++;
            continue;
        } else if (orders[i] == "date") {
            parseDate(orders[i + 1], years, month, day);
            a++;
            i = i + 1;
            continue;
        } else if (orders[i] == "start_time") {
            start_time = stoi(orders[i + 1]);
            b++;
            i = i + 1;
            continue;
        } else if (orders[i] == "end_time") {
            end_time = stoi(orders[i + 1]);
            c++;
            i = i + 1;
            continue;
        } else if (orders[i] == "title") {
            title = space_title(orders, i);
            d++;
            continue;
        } else if (orders[i] == "description") {
            description = space_title(orders, i);
            e++;
            continue;
        } else {
            throw BadRequestException();
        }
    }
    if (a != 1 || b != 1 || c != 1 || d != 1 || f != 1) {
        throw BadRequestException();
    }
}

void check_gust_name(System &system, vector<string> guests, JoinEvent &news) {
    vector<User>::iterator it = system.get_user().begin();
    int check = 0;
    for (; it != system.get_user().end(); it++) {
        vector<string>::iterator it_2 = guests.begin();
        for (; it_2 != guests.end(); it_2++) {
            if (it->get_username() == *it_2) {
                it->get_invitations().push_back(news);
                check++;
                break;
            }
        }
    }
    if (check != guests.size()) {
        throw NotFoundException();
    }
}

void check_format_confirm(System &system, vector<string> orders, int &id)

{
    system.loginPerson();
    if (orders.size() < 5) {
        throw BadRequestException();
    }
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    if (orders[3] == "invitation_id") {
        id = stoi(orders[4]);
    } else {
        throw BadRequestException();
    }
}

void confirm_for_host(System &system, JoinEvent &current) {
    vector<User>::iterator it = system.get_user().begin();
    for (; it != system.get_user().end(); it++) {
        if (it->get_username() == current.get_host()) {
            vector<JoinEvent>::iterator it_2 = it->get_invitations().begin();
            for (; it_2 != it->get_invitations().end(); it_2++) {
                if (current.get_id() == it_2->get_id()) {
                    it_2 = it->get_invitations().erase(it_2);
                    it->get_join().push_back(current);
                    return;
                }
            }
        }
    }
}

bool edit_format(System system, vector<string> orders, int &task_id) {
    system.loginPerson();
    if (orders.size() < 7) {
        throw BadRequestException();
    }
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    for (int i = 0; i < orders.size(); i++) {
        if (orders[i] == "task_id") {
            task_id = stoi(orders[i + 1]);
            return true;
        }
    }
    return false;
}

void check_edit(map<int, Task>::iterator it, int &years, int &month, int &day, string title, string description, int &time) {
    if (day != 0) {
        Date a(years, month, day);
        it->second.get_date() = a;
    }
    if (time != 0) {
        it->second.get_time() = time;
    }
    if (title != "") {
        it->second.get_title() = title;
    }
    if (description != "") {
        it->second.get_description() = description;
    }
}

void print_date(Activity a)
{
    cout<<a.date.get_year();
    if(a.date.get_month()<10){
        cout<<"/0"<< a.date.get_month();
    }
    else{
        cout<<"/"<< a.date.get_month();
    }
    if(a.date.get_day()<10){
        cout<<"/0"<< a.date.get_day();
    }
    else{
        cout<<"/"<< a.date.get_day();
    }
}