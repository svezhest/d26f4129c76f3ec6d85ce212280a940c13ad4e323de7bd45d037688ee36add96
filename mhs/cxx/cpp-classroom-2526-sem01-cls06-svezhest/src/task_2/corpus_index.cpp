#include "corpus_index.hpp"
#include <algorithm>
#include <cctype>
#include <unordered_map>

namespace cls_06 {

CorpusIndex::CorpusIndex(Corpus corpus) : corpus_(std::move(corpus)) {
    for (const auto &doc : corpus_) {
        std::string token;
        for (char c : doc.text) {
            if (std::isspace(c) || std::ispunct(c)) {
                if (!token.empty()) {
                    word_to_docs_[token][&doc]++;
                    token.clear();
                }
            } else {
                token += std::tolower(c);
            }
        }
        if (!token.empty()) {
            word_to_docs_[token][&doc]++;
        }
    }
}

std::vector<const Document *> CorpusIndex::find(std::string_view word) const {
    std::string lowercase_word;
    lowercase_word.reserve(word.size());
    for (char c : word) {
        lowercase_word += std::tolower(c);
    }

    auto it = word_to_docs_.find(lowercase_word);
    if (it == word_to_docs_.end()) {
        return {};
    }

    const auto &doc_freq_map = it->second;
    std::vector<const Document *> result;
    result.reserve(doc_freq_map.size());

    for (const auto &[doc, freq] : doc_freq_map) {
        result.push_back(doc);
    }

    std::sort(result.begin(), result.end(),
              [&doc_freq_map](const Document *a, const Document *b) {
                  const auto &freq_a = doc_freq_map.at(a);
                  const auto &freq_b = doc_freq_map.at(b);
                  if (freq_a != freq_b) {
                      return freq_a > freq_b;
                  }
                  return a->uri < b->uri;
              });

    return result;
}

} // namespace cls_06
