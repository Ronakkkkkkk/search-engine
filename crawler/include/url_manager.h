#pragma once

#include <queue>
#include <string>
#include <unordered_set>

class URLManager
{
private:
    std::queue<std::string> frontier;
    std::unordered_set<std::string> visited;

public:
    void addURL(const std::string& url);

    bool hasNext() const;

    std::string getNext();

    size_t visitedCount() const;
};