#include "../include/downloader.h"

#include <curl/curl.h>

size_t WriteCallback(
    void* contents,
    size_t size,
    size_t nmemb,
    std::string* output)
{
    output->append(
        static_cast<char*>(contents),
        size * nmemb
    );

    return size * nmemb;
}

std::string downloadPage(const std::string& url)
{
    CURL* curl = curl_easy_init();

    std::string html;

    if (curl)
    {
        curl_easy_setopt(
            curl,
            CURLOPT_URL,
            url.c_str()
        );

        curl_easy_setopt(
            curl,
            CURLOPT_WRITEFUNCTION,
            WriteCallback
        );

        curl_easy_setopt(
            curl,
            CURLOPT_WRITEDATA,
            &html
        );

        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }

    return html;
}