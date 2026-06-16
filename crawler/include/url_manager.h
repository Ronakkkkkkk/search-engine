#pragma once

#include <queue>
#include <string>
#include <unordered_set>
#include <mutex>

class URLManager
{
private:
    std::queue<std::string> frontier;
    std::unordered_set<std::string> visited;

    mutable std::mutex mtx;

public:
    void addURL(const std::string& url);

    bool hasNext() const;

    std::string getNext();

    size_t visitedCount() const;
};