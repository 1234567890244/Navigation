#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <utility> // std::pair
#include <cctype> // tolower

//Convert a string to lowercase
std::string toLowerCase(const std::string &input) {
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

//Calculate cosine similarity between two strings
double cosineSimilarity(const std::string &word1, const std::string &word2) {
    //Convert to lowercase
    std::string lowerWord1 = toLowerCase(word1);
    std::string lowerWord2 = toLowerCase(word2);
    //Create frequency vectors for both strings
    std::map<char, int> freq1, freq2;
    for (char c : lowerWord1) freq1[c]++;
    for (char c : lowerWord2) freq2[c]++;
    
    //Calculate dot product and magnitudes of the vectors
    int dotProduct = 0;
    int mag1 = 0, mag2 = 0;
    for (const auto &pair : freq1) {
        dotProduct += pair.second * freq2[pair.first];
        mag1 += pair.second * pair.second;
    }
    for (const auto &pair : freq2) {
        mag2 += pair.second * pair.second;
    }

    //Compute cosine similarity
    return dotProduct / (sqrt(mag1) * sqrt(mag2));
}

//Comparison function to sort by similarity in descending order
bool comparePairs(const std::pair<int, double> &a, const std::pair<int, double> &b) {
    return a.second > b.second; // Higher similarity comes first
}

//Perform fuzzy search using cosine similarity (returning multiple best matches)
std::vector<std::pair<int, std::string>> fuzzySearch(const std::map<int, std::string> &places, const std::string &query, int topN = 3) {
    std::vector<std::pair<int, double>> results;  // Store ID and similarity scores
    std::vector<std::pair<int, std::string>> topResults;
    if (query.size() != 0) {
        for (auto it = places.begin(); it != places.end(); ++it) {
            //Compute similarity using cosine similarity
            double similarity = cosineSimilarity(it->second, query);
            results.push_back(std::make_pair(it->first, similarity));
        }

        //Sort results by similarity
        std::sort(results.begin(), results.end(), comparePairs);

        // Select top N results
        for (int i = 0; i < topN && i < results.size(); ++i) {
            int id = results[i].first;
            topResults.push_back(std::make_pair(id, places.at(id)));
        }
    }

    return topResults;

}

std::map<int, std::string> generatePlaces() {
    //Database: Place ID -> Place Name
    std::map<int, std::string> places;
    places[0] = "Harmonia College";
    places[1] = "Ling College";
    places[2] = "Diligentia College";
    places[3] = "Muse College";
    places[4] = "Amenity Centre";
    places[5] = "North Gate";
    places[6] = "Seventh College";
    places[7] = "Staff Residence";
    places[8] = "Apartment Building";
    places[9] = "Minerva College";
    places[10] = "East Gate";
    places[11] = "Li Wen Hall";
    places[12] = "Run Run Shaw International Conference Centre";
    places[13] = "Administration buiding";
    places[14] = "Teaching Complex";
    places[15] = "Teaching A"; 
    places[16] = "Teaching B";
    places[17] = "Teaching C";
    places[18] = "Teaching D";
    places[19] = "University Library";
    places[20] = "Student centre";
    places[21] = "Lee Yin Yee Building";
    places[22] = "H.L.Tu Building";
    places[23] = "Dao Yuan Building";
    places[24] = "Philp Yu Hong Wong Anita Fung Yee Leung Library";
    places[25] = "Zhi Xin buiding";
    places[26] = "South Gate (Old)";
    places[27] = "Zhi Ren Building";
    places[28] = "Le Tian Building";
    places[29] = "Cheng Dao Building";
    places[30] = "Shaw College (West Block)";
    places[31] = "Shaw College (East Block)";
    places[32] = "South Gate (New)";
    places[33] = "Bell Tower";
    places[34] = "Research Complex";
    places[35] = "Sports Complex";
    places[36] = "University Sports Hall";
    places[37] = "West Gate";
    places[38] = "Track and Field Ground";

    return places;
}
