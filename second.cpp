// Я просто забанил все варианты кроме стринг инт, инт стринг, просто дальше не скомпилится
//Функция дополнительная чеченец, которая двигает выбранную позицию на 1ое место, ну чтобы в файнд быстрее находилось
// РАДИ БОГА используйте с++ 20, я столько времени слил в тартарары, просто неправильно сделав симейк

#include <iostream>
#include <concepts>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

template<typename T1, typename T2>
concept proverka =
        (std::same_as<int, T1> && std::same_as<std::string, T2>) ||
        (std::same_as<int, T2> && std::same_as<std::string, T1>);

template<typename T1, typename T2>
    requires proverka<T1, T2>
class Pair {
public:
    T1 first;
    T2 second;
    Pair(T1 g_first, T2 g_second) {
        first = g_first;
        second = g_second;
    }
    bool operator==(const Pair<T1, T2> &other) const {
        return first == other.first && second == other.second;
    }

    friend std::ostream &operator<<(std::ostream &os, const Pair<T1, T2> &p) {
        os << "(" << p.first << ", " << p.second << ")";
        return os;
    }
};
template<typename T>
void chechen(std::vector<T>& arr, int i) {
    if (i >= 0 && i < arr.size()) {
        std::swap(arr[i], arr[0]);
    } else {
        std::cout << "erorr" << std::endl;
    }
}
int main() {
    std::vector<Pair<std::string, int> > room;
    std::vector<Pair<int, std::string> > course;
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
        if (garb == "put") {
            if (!(ss >> garb)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (garb == "room") {
                std::string g_name;
                int g_aud;
                if (!(ss >> g_name >> g_aud)) {
                    std::cout << "error" << std::endl;
                    continue;
                }
                std::string extra;
                if (ss >> extra) {
                    std::cout << "error" << std::endl;
                    continue;
                }
                room.push_back(Pair(g_name, g_aud));
            } else if (garb == "course") {
                std::string g_title;
                int g_slote;
                if (!(ss >> g_slote >> g_title)) {
                    std::cout << "error" << std::endl;
                    continue;
                }
                std::string extra;
                if (ss >> extra) {
                    std::cout << "error" << std::endl;
                    continue;
                }
                course.push_back(Pair(g_slote, g_title));
            } else {
                std::cout << "error" << std::endl;
                continue;
            }
        } else if (garb == "print") {
            std::string extra;
            if (!(ss >> garb)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (garb == "room") {
                for (const auto& p : room) {
                    std::cout << p << " ";
                }
                std::cout << std::endl << "--------" << "\n";
            } else if (garb == "course") {
                for (const auto& p : course) {
                    std::cout << p << " ";
                }
                std::cout << std::endl << "----------" << "\n";
            } else {
                std::cout << "error" << std::endl;
                continue;
            }
        } else if (garb == "find") {
            std::string extra;
            std::string name;
            if (!(ss >> garb && ss >> name)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (garb == "room") {
                int flag = 0;
                for (const auto& p : room) {
                    if (p.first == name) {
                        std::cout << p << "\n";
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0) {
                    std::cout << "error" << std::endl;
                    continue;
                }
            } else {
                std::cout << "error" << std::endl;
                continue;
            }
        } else if (garb == "quit") {
            std::string extra;
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            break;
        } else if (garb == "eq") {
            std::string extra;
            int i, j;
            if (!(ss >> garb >> i >> j)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (garb == "room") {
                if (i >= room.size() || j >= room.size() || i < 0 || j < 0) {
                    std::cout << "error" << std::endl;
                    continue;
                }
                if (room[i] == room[j]) {
                    std::cout << "equal" << std::endl;
                } else {
                    std::cout << "not equal" << std::endl;
                }
            } else if (garb == "course") {
                if (i >= course.size() || j >= course.size() || i < 0 || j < 0) {
                    std::cout << "error" << std::endl;
                    continue;
                }
                if (course[i] == course[j]) {
                    std::cout << "equal" << std::endl;
                } else {
                    std::cout << "not equal" << std::endl;
                }
            } else {
                std::cout << "error" << std::endl;
                continue;
            }
        } else if (garb == "chechen") {
            int i;
            if (!(ss >> i)) {
                std::cout << "error" << std::endl;
                continue;
            }
            std::string extra;
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            chechen(room, i);
        } else {
            std::cout << "error" << std::endl;
            continue;
        }
    }
}
