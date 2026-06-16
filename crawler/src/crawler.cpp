#include "../include/crawler.h"
#include "../include/downloader.h"
#include "../include/parser.h"
#include "../include/url_manager.h"
#include "../include/thread_pool.h"

#include <fstream>
#include <iostream>
#include <mutex>

void Crawler::run()
{
    URLManager manager;

    manager.addURL("https://example.com");

    ThreadPool pool(4);

    std::mutex pageMutex;

    int pageCount = 0;

    const int MAX_PAGES = 5;

    while(manager.hasNext() && pageCount < MAX_PAGES)
    {
        std::string url = manager.getNext();

        pool.enqueue(
            [url, &manager, &pageCount, &pageMutex]()
            {
                std::cout
                    << "\nThread "
                    << std::this_thread::get_id()
                    << " crawling "
                    << url
                    << "\n";

                std::string html =
                    downloadPage(url);

                if(html.empty())
                {
                    return;
                }

                int pageNumber;

                {
                    std::lock_guard<std::mutex>
                        lock(pageMutex);

                    pageCount++;

                    pageNumber = pageCount;
                }

                std::string filename =
                    "../crawler/data/pages/page" +
                    std::to_string(pageNumber) +
                    ".html";

                std::ofstream file(filename);

                file << html;

                auto links =
                    extractLinks(html);

                for(const auto& link : links)
                {
                    if(link.rfind("http", 0) == 0)
                    {
                        manager.addURL(link);
                    }
                }
            }
        );
    }

    std::cout
        << "\nSubmitted crawl tasks\n";
}