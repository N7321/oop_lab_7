#include "../include/Observer.h"

void Subject::attach(Observer* obs) {
    observers.push_back(obs);
}

void Subject::notify(const std::string& event) {
    for(auto obs : observers) {
        obs->update(event);
    }
}

void ConsoleLog::update(const std::string& event) {
    std::cout << "[КОНСОЛЬ] " << event << std::endl;
}

FileLog::FileLog() {
    log.open("log.txt", std::ios::app);
}

FileLog::~FileLog() {
    if(log.is_open()) {
        log.close();
    }
}

void FileLog::update(const std::string& event) {
    if(log.is_open()) {
        log << "[FILE]" << event << std::endl;
    } else {
        std::cout << "\nЧто то случилось и в общем в файл log.txt ничего не записалось\n";
    }
}