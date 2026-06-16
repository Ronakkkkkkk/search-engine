#include "../include/crawler.h"
#include "../include/downloader.h"
#include "../include/parser.h"
#include "../include/url_manager.h"
#include "../include/thread_pool.h"

#include <atomic>
#include <chrono>
#include <fstream>
#include <iostream>
#include <mutex>

void Crawler::run()
{
    URLManager manager;

    manager.addURL("https://example.com");

    ThreadPool pool(4);

    std::atomic<int> pageCount(0);

    const int MAX_PAGES = 5;

    for(int i = 0; i < 4; i++)
    {
        pool.enqueue(
            [&manager, &pageCount, MAX_PAGES]()
            {
                while(pageCount < MAX_PAGES)
                {
                    std::string url =
                        manager.getNext();

                    if(url.empty())
                    {
                        std::this_thread::sleep_for(
                            std::chrono::milliseconds(100)
                        );

                        continue;
                    }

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
                        continue;
                    }

                    int pageNumber =
                        ++pageCount;

                    std::string filename =
                        "../crawler/data/pages/page" +
                        std::to_string(pageNumber) +
                        ".html";

                    std::ofstream file(filename);

                    file << html;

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
            }
        );
    }

    while(true)
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(200)
        );

        if(pageCount >= MAX_PAGES)
        {
            break;
        }

        if(!manager.hasNext() &&
           pageCount > 0)
        {
            break;
        }
    }

    std::cout
        << "\nCrawled "
        << pageCount.load()
        << " pages\n";

    std::cout
        << "Discovered "
        << manager.visitedCount()
        << " unique URLs\n";
}