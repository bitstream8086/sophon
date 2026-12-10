#pragma once

#include "interest.hpp"
#include "recommendations.hpp"
#include "types.hpp"

#include <string>

namespace sophon::core {

class ArxivArticleDiscovery : public IArticleDiscovery {
public:
    explicit ArxivArticleDiscovery(int max_results = 5);
    std::vector<ArticleRecommendation> discover(const InterestArea& area) override;

private:
    int max_results_;
    static std::string http_get(const std::string& url);
};

}  // namespace sophon::core