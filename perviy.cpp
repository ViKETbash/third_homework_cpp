// новая функция топ 5 без лишнего шлака в команде, выводит не более 5 наибольших по скору чисел


#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <exception>
#include <algorithm>
#include <utility>

struct Strochki {
    int id;
    int score;
    Strochki(int g_id, int g_score) {
        id = g_id;
        score = g_score;
    }
};

class MyError : public std::exception {
public:
    std::string output;
    MyError(std::string garb) {
        output = garb;
    }
    const char *what() const noexcept override {
        return output.c_str();
    }
};

class RangeError : public MyError {
public:
    RangeError() : MyError("vne 0-10") {
    }
};

class StateError : public MyError {
public:
    StateError() : MyError("pustoi zhurnal") {
    }
};

class ParseError : public MyError {
public:
    ParseError() : MyError("plohaya comand") {
    }
};
void top5_top(const std::vector<Strochki>& v) {
    std::vector<std::pair<int, int>> vec;
    for (int i = 0; i < v.size(); i++) {
        vec.push_back(std::make_pair(v[i].score, i));
    }
    std::sort(vec.begin(), vec.end());
    std::reverse(vec.begin(), vec.end());
    for (int i = 0; i < std::min(5, (int)vec.size()); i++) {
        int id = vec[i].second;
        std::cout << v[id].id << ":" << v[id].score << std::endl;
    }
}

int main() {
    std::vector<Strochki> v;
    std::string s;
    while (true) {
        std::getline(std::cin, s);
        s.erase(std::remove(s.begin(), s.end(), '\r'), s.end());
        s.erase(std::remove(s.begin(), s.end(), '\n'), s.end());
        std::stringstream ss;
        ss << s;
        std::string garb;
        if (!(ss >> garb)) {
            continue;
        }
        try {
            if (garb == "add") {
                int g_id, g_score;
                if (!(ss >> g_id >> g_score)) {
                    throw ParseError();
                }
                std::string extra;
                if (ss >> extra) {
                    throw ParseError();
                }
                if (g_score < 0 || g_score > 10) {
                    throw RangeError();
                }
                v.push_back(Strochki(g_id, g_score));
            } else if (garb == "undo") {
                std::string extra;
                if (ss >> extra) {
                    throw ParseError();
                }
                if (v.empty()) {
                    throw StateError();
                }
                v.pop_back();
            } else if (garb == "list") {
                std::string extra;
                if (ss >> extra) {
                    throw ParseError();
                }
                if (v.size() == 0) {
                    std::cout << "empty" << std::endl;
                }
                for (int i = 0; i < v.size(); i++) {
                    std::cout << v[i].id << " : " << v[i].score << std::endl;
                }
                std::cout << "----------" << std::endl;
            } else if (garb == "stop") {
                std::string extra;
                if (ss >> extra) {
                    throw ParseError();
                }
                break;
            } else if (garb == "top5_top") {
                std::string extra;
                if (ss >> extra) {
                    throw ParseError();
                }
                top5_top(v);
                std::cout << "------------" << std::endl;
            } else {
                throw ParseError();
            }
        } catch (const std::exception &e) {
            std::cout << "fail_oshibka: " << e.what() << std::endl;
        }
    }
}
