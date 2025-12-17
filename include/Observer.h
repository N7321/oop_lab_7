#ifndef OBSERVER_H
#define OBSERVER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& event) = 0;
};

class Subject {
private:
    std::vector<Observer*> observers;
    
public:
    void attach(Observer* obs);
    void notify(const std::string& event);
};

class ConsoleLog : public Observer {
public:
    void update(const std::string& event) override;
};

class FileLog : public Observer {
private:
    std::ofstream log;
    
public:
    FileLog();
    ~FileLog();
    void update(const std::string& event) override;
};

#endif