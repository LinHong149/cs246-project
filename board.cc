export module watopoly:board;
import <string>;
import <vector>;
import <memory>;
import :square;
import :property;
import :squares;

export class Board {
    std::vector<std::unique_ptr<Square>> squares;
    std::vector<std::unique_ptr<MonopolyBlock>> blocks;
    std::vector<Property *> properties;
    std::vector<Academic *> academics;
    DCTimsLine *tims = nullptr;

    MonopolyBlock *blockNamed(const std::string &name);
    void addAcademic(const std::string &name);
    void addProperty(std::unique_ptr<Property> p);

  public:
    static const int timsLine = 10;

    Board();
    int size() const;
    Square &squareAt(int i);
    const Square &squareAt(int i) const;
    Property *findProperty(const std::string &name) const;
    Academic *findAcademic(const std::string &name) const;
    MonopolyBlock &blockOf(const Academic &a) const;
    DCTimsLine &getTimsLine() const;
    int distance(int from, int to) const;
    const std::vector<Property *> &getProperties() const;
};
