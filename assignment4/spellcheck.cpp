#include "spellcheck.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <ranges>
#include <set>
#include <vector>
#include <string>

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred);

Corpus tokenize(std::string& source) {
  // identify all iterators to space characters
  auto whitespace_ptrs = find_all(source.begin(), source.end(), ::isspace);
  // generate tokens between consecutive space characters
  auto binary_op = [&source](auto it1, auto it2) {
    return Token(source, it1, it2);
  };

  std::set<Token> tokens;

  // idek what this does, docs dont make any sense
  // holy f i actually got it right alhamdulilah praise god
  std::transform(whitespace_ptrs.begin(), 
  whitespace_ptrs.end()-1, 
  whitespace_ptrs.begin()+1, 
  std::inserter(tokens, tokens.end()), 
  binary_op);

  auto empty = [](auto const& token) {
    return token.content.empty();
  };

  // get rid of empty tokens
  std::erase_if(tokens, empty);

  return tokens;
}

std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  // skip correctly spelled words
  namespace rv = std::ranges::views;

  auto incorrect_token = [&dictionary](Token token) {
    return (dictionary).count(token.content) == 0;
  };

  auto token_to_misspelling = [&dictionary](Token token) {
    // To identify suggestions, we will search through `dictionary` for all the words
    // whose Damerau-Levenshtein distance to `token.content` is exactly `1`.
    
    // lambda within lambda holy will this even compile
    auto off_by_one = [&token](const std::string& word) {
      //std::cout << token.content << " " << word << '\n';
      return levenshtein(token.content, word) == 1;
    };

    auto v2 = dictionary | rv::filter(off_by_one);
    std::set<std::string> suggestions(v2.begin(), v2.end());
    Misspelling m{ token, suggestions };
    return m;
  };

  auto drop_no_suggestions = [](Misspelling m) {
    return !(m.suggestions.empty());
  };

  // i honestly dgaf about this anymore i just wanna move on with life
  // nvm i got it alhamdulilah

  // find one edit away
  // drop misspellings with no suggestions
  auto view = source 
        | rv::filter(incorrect_token)
        | rv::transform(token_to_misspelling)
        | rv::filter(drop_no_suggestions);

  std::set<Misspelling> mispelled(view.begin(), view.end());

  return mispelled;
};

/* Helper methods */

#include "utils.cpp"