#include "../include/url_manager.h"

void URLManager::addURL(const std::string& url)
{
    if (visited.find(url) == visited.end())
    {
        frontier.push(url);
        visited.insert(url);
    }
}

bool URLManager::hasNext() const
{
    return !frontier.empty();
}

std::string URLManager::getNext()
{
    std::string url = frontier.front();
    frontier.pop();

    return url;
}

size_t URLManager::visitedCount() const
{
    return visited.size();
}