#include "../include/downloader.h"
#include "../include/parser.h"
#include "../include/url_manager.h"

#include <fstream>
#include <iostream>

int main()
{
    URLManager manager;

    manager.addURL("https://example.com");

    int pageCount = 0;
    const int MAX_PAGES = 5;

    while(manager.hasNext() && pageCount < MAX_PAGES)
    {
        std::string url = manager.getNext();

        std::cout
            << "\nCrawling: "
            << url
            << "\n";

        std::string html =
            downloadPage(url);

        if(html.empty())
        {
            std::cout
                << "Failed download\n";

            continue;
        }

        pageCount++;

        std::string filename =
            "../crawler/data/pages/page" +
            std::to_string(pageCount) +
            ".html";

        std::ofstream file(filename);

        if (!file.is_open())
        {
            std::cerr << "Failed to create " << filename << "\n";
            continue;
        }

        file << html;
        file.close();

        auto links =
            extractLinks(html);

        std::cout
            << "Found "
            << links.size()
            << " links\n";

        for(const auto& link : links)
        {
            if(link.rfind("http", 0) == 0)
            {
                manager.addURL(link);
            }
        }
    }

    std::cout
        << "\nCrawled "
        << pageCount
        << " pages\n";

    std::cout
        << "Discovered "
        << manager.visitedCount()
        << " unique URLs\n";

    return 0;
}