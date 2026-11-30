export module watopoly:square;
import <string>;
import <vector>;
import :player;

export class Game;

export class Square {
    std::string name;

  public:
    explicit Square(const std::string &name);
    virtual ~Square() = default;
    const std::string &getName() const;
    virtual void onLand(Player &p, Game &g) = 0;
    virtual void onPass(Player &p, Game &g);
    virtual std::vector<std::string> displayLines() const;
};
