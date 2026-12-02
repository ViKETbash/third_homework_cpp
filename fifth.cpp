// стартуем. собственное расширение это ренейм, (изменяет имя очевидно), по сообщению realeased из вывода видно что всё верно обрабатывается до catch
// устал писать на той строке, а ну чекер просто засчет статик инлайн, проверяю кол-во нетривиально
#include <cstring>
#include <algorithm>
#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>

class StrazhLowtaba {
public:
    static inline int counter = 0;
    int flag = 0;
    std::string name;
    StrazhLowtaba(const std::string &g_name) : name(g_name), flag(1) {
        std::cout << "acquired " << name << std::endl;
        counter++;
    }
    StrazhLowtaba(const StrazhLowtaba &) = delete;
    StrazhLowtaba &operator=(const StrazhLowtaba &) = delete;
    void use() {
        if (flag == 1) {
            std::cout << "using " << name << std::endl;
        }
    }
    ~StrazhLowtaba() {
        if (flag == 1) {
            std::cout << "released " << name << std::endl;
            flag = 0;
            counter--;
        }
    }
    void rename(const std::string &g_name) {
        if (flag == 1) {
            name = g_name;
        }
    }
    static int check() {
        return counter;
    }
};

int main() {
    for (int i = 0; i < 1; i++) {
        StrazhLowtaba guard("Strogo");
        guard.use();
        guard.rename("superbossmolokosos");
        guard.use();
    }
    if (StrazhLowtaba::check() == 0) {
        std::cout << "free" << std::endl;
    }
    try {
        for (int i = 0; i < 1; i++) {
            StrazhLowtaba guard("Strogo");
            guard.use();
            throw std::runtime_error("Stariy_bog_slomal_vse");
        }
    } catch (std::runtime_error &e) {
        std::cout << "fail on: " << e.what() << std::endl;
    }
    if (StrazhLowtaba::check() == 0) {
        std::cout << "free" << std::endl;
    }
}
