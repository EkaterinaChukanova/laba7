#include "Observer.hpp"
#include <iostream>
#include <fstream>
#include <ctime>

void ConsoleObserver::update(const std::string& msg) {
    std::cout << "[LOG] " << msg << "\n";
}

struct FileObserver::Impl {
    std::ofstream file;
    Impl(const std::string& f) : file(f, std::ios::app) {}
};

FileObserver::FileObserver(const std::string& fname)
    : pimpl(std::make_unique<Impl>(fname)) {}

FileObserver::~FileObserver() = default;

void FileObserver::update(const std::string& msg) {
    if (pimpl && pimpl->file.is_open()) {
        auto t = std::time(nullptr);
        char buf[100];
        std::strftime(buf, sizeof buf, "%H:%M:%S", std::localtime(&t));
        pimpl->file << "[" << buf << "] " << msg << "\n";
        pimpl->file.flush();
    }
}