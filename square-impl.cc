module watopoly;
import <string>;
import <vector>;
import <sstream>;

Square::Square(const std::string &name) : name{name} {}

const std::string &Square::getName() const {
    return name;
}

void Square::onPass(Player &, Game &) {}

std::vector<std::string> Square::displayLines() const {
    std::vector<std::string> lines;
    std::istringstream iss{name};
    std::string word;
    std::string line;
    while (iss >> word) {
        if (!line.empty() && line.size() + 1 + word.size() > 7) {
            lines.push_back(line);
            line = word;
        } else {
            line += (line.empty() ? "" : " ") + word;
        }
    }
    if (!line.empty()) lines.push_back(line);
    return lines;
}
