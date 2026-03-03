#ifndef FUZZY_SEARCH_H
#define FUZZY_SEARCH_H

#include <string>
#include <vector>
#include <map>

//Convert a string to lowercase
std::string toLowerCase(const std::string &input);

//Calculate cosine similarity between two strings
double cosineSimilarity(const std::string &word1, const std::string &word2);

//Comparison function to sort by similarity in descending order
bool comparePairs(const std::pair<int, double> &a, const std::pair<int, double> &b);

//Perform fuzzy search using cosine similarity (returning multiple best matches)
std::vector<std::pair<int, std::string>> fuzzySearch(const std::map<int, std::string> &places, const std::string &query, int topN = 3);
std::map<int, std::string> generatePlaces();

#endif //FUZZY_SEARCH_H
