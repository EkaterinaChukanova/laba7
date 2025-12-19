#ifndef OBSERVER_HPP
#define OBSERVER_HPP

#include <string>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& msg) = 0;
};

class ConsoleObserver : public Observer {
public:
    void update(const std::string& msg) override;
};

class FileObserver : public Observer {
public:
    FileObserver(const std::string& fname = "log.txt");
    ~FileObserver();
    void update(const std::string& msg) override;
private:
    struct Impl;
    std::unique_ptr<Impl> pimpl;
};

#endif