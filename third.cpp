// я бахнул ероры по аналогии с прошлыми заданиями потому что могу объяснений не будет

#include <cstring>
#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>

class Draft {
public:
    char* data;
    size_t size;
    size_t capacity;
    Draft() : data(nullptr), size(0), capacity(0) {}
    ~Draft() {
        delete[] data;
    }
    Draft(const Draft& other) : data(nullptr), size(other.size), capacity(other.capacity) {
        if (capacity > 0) {
            data = new char[capacity + 1];
            std::copy(other.data, other.data + size + 1, data);
        }
    }
    Draft(Draft&& other) noexcept : data(other.data), size(other.size), capacity(other.capacity) {
        other.data = nullptr;
        other.capacity = 0;
        other.size = 0;
    }
    void swap(Draft& other) noexcept {
        std::swap(data, other.data);
        std::swap(capacity, other.capacity);
        std::swap(size, other.size);
    }
    Draft& operator=(const Draft& other) {
        if (this != &other) {
            Draft garb(other);
            swap(garb);
        }
        return *this;
    }
    Draft& operator=(Draft&& other) noexcept {
        if (this != &other) {
            Draft garb(std::move(other));
            swap(garb);
        }
        return *this;
    }
    void append(const char* s) {
        if (s == nullptr) {
            return;
        }
        size_t g_len = std::strlen(s);
        if (g_len == 0) {
            return;
        }
        size_t g_size = size + g_len;
        if (g_size > capacity) {
            size_t g_capacity = capacity;
            if (g_capacity == 0) {
                g_capacity = 1;
            }
            while (g_capacity < g_size) {
                g_capacity *= 2;
            }
            char* g_data = new char[g_capacity + 1];
            if (data != nullptr) {
                std::copy(data, data + size, g_data);
            }
            std::copy(s, s + g_len, g_data + size);
            g_data[g_size] = '\0';
            delete[] data;
            capacity = g_capacity;
            data = g_data;
        } else {
            std::copy(s, s + g_len, data + size);
            data[g_size] = '\0';
        }
        size = g_size;
    }
    void append(const std::string& s) {
        append(s.c_str());
    }
    void clear() {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }
    friend std::ostream& operator<<(std::ostream& out, const Draft& g_d) {
        if (g_d.size == 0) {
            out << "(empty)";
        } else {
            out << g_d.data;
        }
        return out;
    }
};

int main() {
    std::map<std::string, Draft> m;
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
        if (garb == "new") {
            std::string extra, g_name;
            if (!(ss >> g_name)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            m[g_name].clear();
        } else if (garb == "append") {
            std::string extra, g_name, g_text;
            if (!(ss >> g_name >> g_text)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra || m.find(g_name) == m.end()) {
                std::cout << "error" << std::endl;
                continue;
            }
            m[g_name].append(g_text);
        } else if (garb == "copy") {
            std::string extra, g_dst, g_src;
            if (!(ss >> g_dst >> g_src)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra || m.find(g_dst) == m.end() ||
                m.find(g_src) == m.end()) {
                std::cout << "error" << std::endl;
                continue;
                }
            m[g_dst] = m[g_src];
        } else if (garb == "move") {
            std::string extra, g_dst, g_src;
            if (!(ss >> g_dst >> g_src)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra || m.find(g_dst) == m.end() ||
                m.find(g_src) == m.end()) {
                std::cout << "error" << std::endl;
                continue;
                }
            m[g_dst] = std::move(m[g_src]);
        } else if (garb == "show") {
            std::string extra, g_name;
            if (!(ss >> g_name)) {
                std::cout << "error" << std::endl;
                continue;
            }
            if (ss >> extra || m.find(g_name) == m.end()) {
                std::cout << "error" << std::endl;
                continue;
            }
            std::cout << m[g_name] << std::endl;
        } else if (garb == "quit") {
            std::string extra;
            if (ss >> extra) {
                std::cout << "error" << std::endl;
                continue;
            }
            break;
        } else {
            std::cout << "error" << std::endl;
            continue;
        }
    }
}
