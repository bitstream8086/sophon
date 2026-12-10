#include "sophon/core/arxiv_article_discovery.hpp"

#include <algorithm>
#include <curl/curl.h>
#include <string>

namespace sophon::core {

namespace {
size_t write_cb(void* contents, size_t size, size_t nmemb, void* userp) {
    auto* s = static_cast<std::string*>(userp);
    s->append(static_cast<char*>(contents), size * nmemb);
    return size * nmemb;
}

std::string between(const std::string& s, const std::string& a, const std::string& b, std::size_t start) {
    auto i = s.find(a, start);
    if (i == std::string::npos) return "";
    i += a.size();
    auto j = s.find(b, i);
    if (j == std::string::npos) return "";
    return s.substr(i, j - i);
}
}  // namespace

ArxivArticleDiscovery::ArxivArticleDiscovery(int max_results) : max_results_(max_results) {}

std::string ArxivArticleDiscovery::http_get(const std::string& url) {
    CURL* curl = curl_easy_init();
    std::string body;
    if (!curl) return body;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "sophon/0.1");
    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    if (res != CURLE_OK) return "";
    return body;
}

std::vector<ArticleRecommendation> ArxivArticleDiscovery::discover(const InterestArea& area) {
    std::vector<ArticleRecommendation> out;
    std::string query = area.name;
    if (!area.keywords.empty()) {
        query = area.keywords.front();
        for (std::size_t i = 1; i < area.keywords.size(); ++i) query += "+AND+" + area.keywords[i];
    }
    // replace spaces with +
    std::string q;
    for (char c : query) q += (c == ' ') ? '+' : c;
    std::string url = "http://export.arxiv.org/api/query?search_query=all:" + q +
                      "&start=0&max_results=" + std::to_string(max_results_);
    std::string body = http_get(url);
    if (body.empty()) return out;

    std::size_t pos = 0;
    while ((pos = body.find("<entry>", pos)) != std::string::npos) {
        auto end = body.find("</entry>", pos);
        if (end == std::string::npos) break;
        std::string entry = body.substr(pos, end - pos);
        ArticleRecommendation rec;
        rec.interest_area_id = area.id;
        rec.title = between(entry, "<title>", "</title>", 0);
        // trim newlines
        rec.url = between(entry, "<id>", "</id>", 0);
        rec.summary = between(entry, "<summary>", "</summary>", 0);
        rec.discovered_at = now();
        // generate id properly
        rec.id = "article_" + std::to_string(out.size());
        out.push_back(rec);
        pos = end + 8;
    }
    return out;
}

}  // namespace sophon::core
