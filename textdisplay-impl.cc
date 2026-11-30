module textdisplay;
import <iostream>;
import <string>;
import <vector>;
import observer;
import watopoly;

namespace {
const int cellWidth = 7;
const int cellHeight = 5;
const int side = 11;

std::string pad(const std::string &s) {
    std::string result = s.substr(0, cellWidth);
    result.resize(cellWidth, ' ');
    return result;
}

std::vector<std::string> logo() {
    const std::vector<std::vector<std::string>> letters = {
        {"#   #", "#   #", "# # #", "# # #", "#####"},
        {" ## ", "#  #", "####", "#  #", "#  #"},
        {"#####", "  #  ", "  #  ", "  #  ", "  #  "},
        {" ### ", "#   #", "#   #", "#   #", " ### "},
        {"### ", "#  #", "### ", "#   ", "#   "},
        {" ### ", "#   #", "#   #", "#   #", " ### "},
        {"#   ", "#   ", "#   ", "#   ", "####"},
        {"#   #", " # # ", "  #  ", "  #  ", "  #  "},
    };
    std::vector<std::string> rows(5);
    for (int r = 0; r < 5; ++r) {
        for (std::size_t i = 0; i < letters.size(); ++i) {
            rows[r] += (i ? " " : "") + letters[i][r];
        }
    }
    std::size_t width = rows[0].size() + 2;
    std::vector<std::string> lines;
    lines.push_back(" " + std::string(width, '_') + " ");
    for (const std::string &row : rows) lines.push_back("| " + row + " |");
    lines.push_back("|" + std::string(width, '_') + "|");
    return lines;
}
}

TextDisplay::TextDisplay(const Game &game, std::ostream &out) : game{game}, out{out} {}

void TextDisplay::notify(Subject &) {
    out << *this;
}

std::vector<std::string> TextDisplay::cell(int position) const {
    std::vector<std::string> rows(cellHeight, std::string(cellWidth, ' '));
    std::vector<std::string> lines = game.getBoard().squareAt(position).displayLines();
    for (std::size_t i = 0; i < lines.size() && i < 3; ++i) rows[i] = pad(lines[i]);
    std::string pieces;
    for (const auto &p : game.getPlayers()) {
        if (p->getPosition() == position) pieces += p->getPiece();
    }
    rows[3] = pad(pieces);
    rows[4] = std::string(cellWidth, '_');
    return rows;
}

void TextDisplay::print(std::ostream &os) const {
    const int width = side * (cellWidth + 1) + 1;
    const int inner = width - 2 * (cellWidth + 2);
    os << std::string(width, '_') << '\n';

    std::vector<std::vector<std::string>> row;
    for (int i = 0; i < side; ++i) row.push_back(cell(20 + i));
    for (int r = 0; r < cellHeight; ++r) {
        os << '|';
        for (const auto &c : row) os << c[r] << '|';
        os << '\n';
    }

    std::vector<std::string> art = logo();
    const int artStart = 19;
    const int artLeft = (inner - static_cast<int>(art[0].size())) / 2;
    for (int k = 0; k < 9; ++k) {
        std::vector<std::string> left = cell(19 - k);
        std::vector<std::string> right = cell(31 + k);
        for (int r = 0; r < cellHeight; ++r) {
            int line = k * cellHeight + r;
            std::string middle(inner, k == 8 && r == cellHeight - 1 ? '_' : ' ');
            int artLine = line - artStart;
            if (artLine >= 0 && artLine < static_cast<int>(art.size())) {
                middle.replace(artLeft, art[artLine].size(), art[artLine]);
            }
            os << '|' << left[r] << '|' << middle << '|' << right[r] << "|\n";
        }
    }

    row.clear();
    for (int i = 0; i < side; ++i) row.push_back(cell(10 - i));
    for (int r = 0; r < cellHeight; ++r) {
        os << '|';
        for (const auto &c : row) os << c[r] << '|';
        os << '\n';
    }
    os.flush();
}

std::ostream &operator<<(std::ostream &os, const TextDisplay &display) {
    display.print(os);
    return os;
}
