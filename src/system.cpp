#include "system.hpp"
#include "utils.hpp"
#include "constants.hpp"
#include "algorithm"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

vector<Date> &System::get_holiday() { return holiday_date; }
vector<User> &System::get_user() { return person; }
int System::get_join_id() { return join_id++; }

void System::receiveFile(string &file_path) {
    ifstream file(file_path);
    string line;
    getline(file, line);
    int year, month, day;
    char qoute;
    while (getline(file, line)) {
        istringstream ss(line);
        ss >> day;
        ss >> qoute;
        ss >> month;
        ss >> qoute;
        ss >> year;
        Date a(year, month, day);
        get_holiday().push_back(a);
    }
}

bool System::loginPerson() {
    vector<User>::iterator it_2 = get_user().begin();
    for (; it_2 != get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            return true;
        }
    }
    throw PermissionDeniedException();
}

void System::signUp(vector<string> orders) {
    string username, password;
    vector<User>::iterator it_2 = get_user().begin();
    for (; it_2 != get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            throw PermissionDeniedException();
        }
    }
    order_format(username, password, orders);
    vector<User>::iterator it = get_user().begin();
    for (; it != get_user().end(); it++) {
        if (username == it->get_username()) {
            throw BadRequestException();
        }
    }
    User a(username, password);
    a.get_presense() = true;
    get_user().push_back(a);
}

void System::login(vector<string> orders) {
    string username, password;
    order_format(username, password, orders);
    vector<User>::iterator it = get_user().begin();
    bool check = false;
    for (; it != get_user().end(); it++) {
        if (username == it->get_username()) {
            check = true;
        }
        if (it->get_presense() == true) {
            throw PermissionDeniedException();
        }
        if (username == it->get_username() && password != it->get_password()) {
            throw PermissionDeniedException();
        }
    }
    if (check == false) {
        throw NotFoundException();
    }
    vector<User>::iterator it_2 = get_user().begin();
    for (; it_2 != get_user().end(); it_2++) {
        if (username == it_2->get_username()) {
            it_2->get_presense() = true;
        }
    }
}

bool System::logout(vector<string> orders) {
    vector<User>::iterator it_2 = get_user().begin();
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    for (; it_2 != get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            it_2->get_presense() = false;
            return true;
        }
    }
    throw PermissionDeniedException();
}

void System::addEvent(vector<string> orders) {
    int start_time, duration;
    int years, month, day;
    string title, description = "";
    loginPerson();
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    if (orders.size() < 11) {
        throw BadRequestException();
    }
    event_order_format(orders, years, month, day, start_time, duration, title, description);
    Date a(years, month, day);
    vector<Date> dates;
    dates.push_back(a);
    join_interference(*this, dates, start_time, duration);
    normal_interference(*this, a, start_time, duration);
    daily_interference(*this, dates, start_time, duration);
    Weekly_interference(*this, dates, start_time, duration);
    monthly_interference(*this, dates, start_time, duration);
    vector<Date>::iterator it = get_holiday().begin();
    for (; it != get_holiday().end(); it++) {
        if (it->equals(a)) {
            throw HolidayFoundException();
        }
    }
    vector<User>::iterator it_2 = get_user().begin();
    NormalEvent b(title, description, start_time, duration, a);
    for (; it_2 != get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            int new_id = it_2->get_next_id();
            it_2->get_normal().insert({new_id, b});
            break;
        }
    }
}

void System::addPeriodicEvent(vector<string> orders) {
    int start_time, duration, day = 0;
    int start_years, start_month, start_day;
    int end_years, end_month, end_day;
    string title, description = "", type;
    vector<string> week_days;
    loginPerson();
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    if (orders.size() < 15) {
        throw BadRequestException();
    }
    for (int i = 3; i < orders.size(); i++) {
        if (orders[i] == "type") {
            if (orders[i + 1] != "Daily" && orders[i + 1] != "Weekly" && orders[i + 1] != "Monthly") {
                throw BadRequestException();
            }
            type = orders[i + 1];
        }
    }
    if (type == "Daily") {
        add_daily(*this, orders, start_years, start_month, start_day, end_years, end_month, end_day, start_time, duration, title, description, week_days);
    } else if (type == "Weekly") {
        add_weekly(*this, orders, start_years, start_month, start_day, end_years, end_month, end_day, start_time, duration, title, description, week_days);
    } else if (type == "Monthly") {
        add_monthly(*this, orders, start_years, start_month, start_day, end_years, end_month, end_day, start_time, duration, title, description, week_days, day);
    }
}

void System::addTask(vector<string> orders) {
    int years, month, day, time;
    string title, description;
    loginPerson();
    if (orders.size() < 9) {
        throw BadRequestException();
    }
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    task_format(*this, orders, years, month, day, title, description, time);
    Date a(years, month, day);
    vector<User>::iterator it_2 = get_user().begin();
    Task news(a, time, title, description);
    for (; it_2 != get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            int new_id = it_2->get_next_id();
            it_2->get_task().insert({new_id, news});
            break;
        }
    }
}

void System::deleteTask(vector<string> orders) {
    loginPerson();
    int task_id = delet_formet(orders);
    vector<User>::iterator it_2 = get_user().begin();
    for (; it_2 != get_user().end(); ++it_2) {
        if (it_2->get_presense() == true) {
            auto &tasks = it_2->get_task();
            if (tasks.find(task_id) == tasks.end()) {
                throw NotFoundException();
            }
            tasks.erase(task_id);
        }
    }
}

void System::addJoinEvent(vector<string> &orders) {
    int end_time, start_time;
    string title, description;
    int years, month, day;
    vector<string> guests;
    loginPerson();
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    if (orders.size() < 13) {
        throw BadRequestException();
    }
    check_format(*this, orders, guests, years, month, day, title, description, end_time, start_time);
    Date a(years, month, day);
    vector<Date> dates;
    dates.push_back(a);
    join_interference(*this, dates, start_time, end_time - start_time);
    normal_interference(*this, a, start_time, end_time - start_time);
    daily_interference(*this, dates, start_time, end_time - start_time);
    Weekly_interference(*this, dates, start_time, end_time - start_time);
    monthly_interference(*this, dates, start_time, end_time - start_time);
    vector<Date>::iterator it = get_holiday().begin();
    for (; it != get_holiday().end(); it++) {
        if (it->equals(a)) {
            throw HolidayFoundException();
        }
    }
    JoinEvent news(title, description, start_time, end_time, a, guests);
    vector<User>::iterator it_2 = get_user().begin();
    for (; it_2 != get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            news.get_host() = it_2->get_username();
            news.get_id() = get_join_id();
            check_gust_name(*this, guests, news);
            it_2->get_invitations().push_back(news);
            break;
        }
    }
}

void System::confirmJoinEvent(vector<string> orders) {
    int id = 0, b = 0;
    int check = 0, check_id = 0;
    bool current;
    check_format_confirm(*this, orders, id);
    vector<User>::iterator it = get_user().begin();
    for (; it != get_user().end(); it++) {
        if (it->get_presense() == true) {
            current = true;
            vector<JoinEvent>::iterator it_2 = it->get_invitations().begin();
            for (; it_2 != it->get_invitations().end(); it_2++) {
                if (it->get_username() == it_2->get_host()) {
                    check++;
                    check_id++;
                    b = it->get_invitations().size();
                    continue;
                }
                if (it_2->get_id() == id) {
                    Date a = it_2->getDate();
                    vector<Date> dates;
                    dates.push_back(a);
                    JoinEvent current = *it_2;
                    b = it->get_invitations().size();
                    it_2 = it->get_invitations().erase(it_2);
                    join_interference(*this, dates, current.getStartTime(), current.getDuration() - current.getStartTime());
                    normal_interference(*this, a, current.getStartTime(), current.getDuration() - current.getStartTime());
                    daily_interference(*this, dates, current.getStartTime(), current.getDuration() - current.getStartTime());
                    Weekly_interference(*this, dates, current.getStartTime(), current.getDuration() - current.getStartTime());
                    monthly_interference(*this, dates, current.getStartTime(), current.getDuration() - current.getStartTime());
                    it->get_join().push_back(current);
                    confirm_for_host(*this, current);
                    break;
                } else {
                    b = it->get_invitations().size();
                    check_id++;
                }
            }
        } else {
            continue;
        }
        if (check_id == b) {
            throw NotFoundException();
        }
        if (check == b) {
            throw EmptyListException();
        }
    }
}

void System::rejectJoinEvent(vector<string> orders) {
    int id, a = 0, check = 0;
    check_format_confirm(*this, orders, id);
    vector<User>::iterator it = get_user().begin();
    for (; it != get_user().end(); it++) {
        if (it->get_presense() == true) {
            vector<JoinEvent>::iterator it_2 = it->get_invitations().begin();
            for (; it_2 != it->get_invitations().end(); it_2++) {
                if (it_2->get_id() == id && it_2->get_host() != it->get_username()) {
                    a = it->get_invitations().size();
                    it_2 = it->get_invitations().erase(it_2);
                    break;
                } else {
                    a = it->get_invitations().size();
                    check++;
                }
            }
        } else {
            continue;
        }
        if (check == a) {
            throw NotFoundException();
        }
    }
}

void System::handleReportCommand(vector<string> orders) {
    loginPerson();
    Date from(1404, 1, 1);
    Date to(1404, 1, 1);
    string filter_type = "";
    for (size_t i = 3; i < orders.size(); i++) {
        if (orders[i] == "from") {
            int y, m, d;
            parseDate(orders[i + 1], y, m, d);
            from = Date(y, m, d);
            i++;
        } else if (orders[i] == "to") {
            int y, m, d;
            parseDate(orders[i + 1], y, m, d);
            to = Date(y, m, d);
            i++;
        } else if (orders[i] == "type") {
            filter_type = orders[i + 1];
            if (filter_type != EVENT && filter_type != periodic_event && filter_type != task && filter_type != JOIN_EVENT) {
                throw BadRequestException();
            }
            i++;
        } else {
            throw BadRequestException();
        }
    }
    vector<User>::iterator it_2 = get_user().begin();
    for (; it_2 != get_user().end(); ++it_2) {
        if (it_2->get_presense() == true) {
            it_2->generateReport(from, to, filter_type);
        }
    }
}

void System::viewInvitation(vector<string> &orders) {
    int check = 0;
    bool current = false;
    loginPerson();
    if (orders[2] != "?") {
        throw BadRequestException();
    }
    vector<User>::iterator it = get_user().begin();
    for (; it != get_user().end(); it++) {
        if (it->get_presense() == true) {
            current = true;
            sort(it->get_invitations().begin(), it->get_invitations().end(), [](JoinEvent &a, JoinEvent &b) {return a.get_id() < b.get_id();});
            vector<JoinEvent>::iterator it_2 = it->get_invitations().begin();
            for (; it_2 != it->get_invitations().end(); it_2++) {
                if (it_2->get_host() == it->get_username()) {
                    check++;
                    continue;
                }
                cout << it_2->get_id() << ": \"" << it_2->getTitle() << "\"  " ;
                cout<<it_2->getDate().get_year();
                if(it_2->getDate().get_month()<10){
                cout<<"/0"<< it_2->getDate().get_month();
                }
                else{
                cout<<"/"<< it_2->getDate().get_month();
                }
                if(it_2->getDate().get_day()<10){
                cout<<"/0"<< it_2->getDate().get_day();
                }
                else{
                cout<<"/"<< it_2->getDate().get_day();
                }
                cout<< "  " << it_2->getStartTime() << " _ " << it_2->getDuration() << endl;
            }
        }
        if (current && check == it->get_invitations().size()) {
            throw EmptyListException();
        }
        if (current == true) { break; }
    }
}

void System::editTask(vector<string> orders) {
    int years = 0, month = 0, day = 0, time = 0;
    string title = "", description = "";
    int task_id;
    if (!edit_format(*this, orders, task_id)) {
        throw NotFoundException();
    }
    task_format(*this, orders, years, month, day, title, description, time);
    vector<User>::iterator it_2 = get_user().begin();
    for (; it_2 != get_user().end(); it_2++) {
        if (it_2->get_presense() == true) {
            map<int, Task>::iterator it = it_2->get_task().begin();
            for (; it != it_2->get_task().end(); it++) {
                if (it->first == task_id) {
                    check_edit(it, years, month, day, title, description, time);
                }
            }
        }
    }
}

void System::receiveCommand() {
    string line;
    string command;
    istream &file = cin;
    while (getline(file, line)) {
        istringstream ss(line);
        string order;
        vector<string> orders;
        try {
            while (ss >> order) {
                orders.push_back(order);
            }
            if (orders.empty()) continue;
            if (orders.size() < 3) throw BadRequestException();
            if (orders[0] == POST) {
                if (orders[1] == signup) {
                    signUp(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == LOGIN) {
                    login(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == LOGOUT) {
                    logout(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == EVENT) {
                    addEvent(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == periodic_event) {
                    addPeriodicEvent(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == task) {
                    addTask(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == JOIN_EVENT) {
                    addJoinEvent(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == "confirm_join_event") {
                    confirmJoinEvent(orders);
                    cout << "OK" << endl;
                } else if (orders[1] == "reject_join_event") {
                    rejectJoinEvent(orders);
                    cout << "OK" << endl;
                } else {
                    throw NotFoundException();
                }
            } else if (orders[0] == GET) {
                if (orders[1] == REPORT) {
                    handleReportCommand(orders);
                } else if (orders[1] == JOIN_EVENT) {
                    viewInvitation(orders);
                } else {
                    throw NotFoundException();
                }
            } else if (orders[0] == DELETE) {
                if (orders[1] == task) {
                    deleteTask(orders);
                    cout << "Ok" << endl;
                } else {

throw NotFoundException();
                }
            } else if (orders[0] == PUT) {
                if (orders[1] == task) {
                    editTask(orders);
                    cout << "Ok" << endl;
                } else {
                    throw NotFoundException();
                }
            } else {
                throw BadRequestException();
            }
        } catch (const BadRequestException &ex) {
            cout << ex.what() << endl;
        } catch (const NotFoundException &ex) {
            cout << ex.what() << endl;
        } catch (const PermissionDeniedException &ex) {
            cout << ex.what() << endl;
        } catch (const OverlapException &ex) {
            cout << ex.what() << endl;
        } catch (const HolidayFoundException &ex) {
            cout << ex.what() << endl;
        } catch (const EmptyListException &ex) {
            cout << ex.what() << endl;
        } catch (const exception &ex) {
            cout << ex.what() << endl;
        }
        orders.clear();
    }
}