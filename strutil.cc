export module strutil;
import <string>;
import <vector>;
import <sstream>;

export bool isNumber(const std::string &s) {
    if (s.empty() || s.size() > 9) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

export int toInt(const std::string &s) {
    return std::stoi(s);
}

export std::vector<std::string> splitWords(const std::string &line) {
    std::istringstream iss{line};
    std::vector<std::string> words;
    std::string word;
    while (iss >> word) words.push_back(word);
    return words;
}
