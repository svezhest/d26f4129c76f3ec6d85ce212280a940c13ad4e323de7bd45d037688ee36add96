#pragma once
#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace cls_06 {

struct Document {
    std::string uri;
    std::string text;
};

using Corpus = std::vector<Document>;

class CorpusIndex {
  public:
    explicit CorpusIndex(Corpus corpus);

    CorpusIndex(const CorpusIndex &) = delete;
    CorpusIndex &operator=(const CorpusIndex &) = delete;

    CorpusIndex(CorpusIndex &&) = default;
    CorpusIndex &operator=(CorpusIndex &&) = default;

    std::vector<const Document *> find(std::string_view word) const;

  private:
    Corpus corpus_;
    std::unordered_map<std::string,
                       std::unordered_map<const Document *, size_t>>
        word_to_docs_;
};

} // namespace cls_06
