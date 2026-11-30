export module watopoly:board;
import <string>;
import <vector>;
import <memory>;
import :square;
import :property;

export class Board {
    std::vector<std::unique_ptr<Square>> squares;
    std::vector<std::unique_ptr<MonopolyBlock>> blocks;
    std::vector<Property *> properties;
    std::vector<Academic *> academics;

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
    const std::vector<Property *> &getProperties() const;
};
