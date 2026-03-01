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
  std::cout << "source" << '\n';
  // identify all iterators to space characters
  auto whitespace_ptrs = find_all(source.begin(), source.end(), ::isspace);
  // generate tokens between consecutive space characters
  auto binary_op = [&source](auto it1, auto it2) {
    return Token(source, it1, it2);
  };

  std::set<Token> tokens;

  // idek what this does, docs dont make any sense
  std::transform(whitespace_ptrs.begin(), 
  whitespace_ptrs.end()-1, 
  whitespace_ptrs.begin()+1, 
  std::inserter(tokens, tokens.end()), 
  binary_op);

  // get rid of empty tokens
  for (const auto& token : tokens) {
    std::cout << "token: " << token.content << '\n';
  }

  return Corpus();
}

std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  /* TODO: Implement this method */
  return std::set<Misspelling>();
};

/* Helper methods */

#include "utils.cpp"