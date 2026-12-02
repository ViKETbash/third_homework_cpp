//честно думать уже тяжко, доп функция чисто из условия >= k, лямюда дернута буквально аналогично ранее написанной штуке а лямбд даже 3 вышло, ошалеть


#include <cstring>
#include <algorithm>
#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

struct Request {
    int id;
    int course;
    int priority;
    Request(int g_id, int g_course, int g_priority) {
        id = g_id;
        course = g_course;
        priority = g_priority;
    }
};
struct IsCourse {
    int c;
    IsCourse(int g_c) {
        c = g_c;
    }
    bool operator()(const Request& r) const {
        return r.course == c;
    }
};
void filterRequests(std::vector<Request>& g_v, std::function<bool(const Request&)> pred) {
    g_v.erase(std::remove_if(g_v.begin(), g_v.end(), [&](const Request& r) {return !pred(r);}), g_v.end());
}

int main() {
    std::vector<Request> v;
    std::string s;
    while (true) {
        std::getline(std::cin, s);
        s.erase(std::remove(s.begin(), s.end(), '\r'), s.end());
        s.erase(std::remove(s.begin(), s.end(), '\n'), s.end());
        std::stringstream ss;
        ss << s;
        std::string garb;
        if (!(ss >> garb)) {
            std::cout << "error" << std::endl;
            continue;
        }
        if (garb == "add") {
            int g_id, g_course, g_priority;
            if (!(ss >> g_id >> g_course >> g_priority)) {
                std::cout << "error" << std::endl;
                continue;
            }
            std::string extra;
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            v.push_back(Request(g_id, g_course, g_priority));
        } else if (garb == "print") {
            std::string extra;
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (v.empty()) {
                std::cout << "(empty)" << std::endl;
                continue;
            }
            for (auto& p : v) {
                std::cout << p.id << ":" << p.course << ":" << p.priority << ' ';
            }
            std::cout << std::endl;
        } else if (garb == "filter_course") {
            std::string extra;
            int c;
            if (!(ss >> c)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            IsCourse f(c);
            filterRequests(v, f);
        } else if (garb == "quit") {
            std::string extra;
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            break;
        } else if (garb == "sort_priority") {
            std::string extra;
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            std::sort(v.begin(), v.end(), [](const Request& a, const Request& b) {return a.priority > b.priority;});
        } else if (garb == "my_filtr") {
            std::string extra;
            int k;
            if (!(ss >> k)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            filterRequests(v, [k](const Request& r) {return r.priority >= k;});
        } else {
            std::cout << "error" << std::endl;
            continue;
        }
    }
}
