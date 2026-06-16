#include "../include/url_manager.h"

void URLManager::addURL(const std::string& url)
{
    std::lock_guard<std::mutex> lock(mtx);

    if (visited.find(url) == visited.end())
    {
        frontier.push(url);
        visited.insert(url);
    }
}

bool URLManager::hasNext() const
{
    std::lock_guard<std::mutex> lock(mtx);

    return !frontier.empty();
}

std::string URLManager::getNext()
{
    std::lock_guard<std::mutex> lock(mtx);

    if(frontier.empty())
    {
        return "";
    }

    std::string url = frontier.front();

    frontier.pop();

    return url;
}

size_t URLManager::visitedCount() const
{
    std::lock_guard<std::mutex> lock(mtx);

    return visited.size();
}