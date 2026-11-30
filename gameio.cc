export module watopoly:gameio;
import <iostream>;
import <string>;
import <memory>;

export class Game;

export class GameIO {
  public:
    static bool save(const Game &g, const std::string &file);
    static std::unique_ptr<Game> load(const std::string &file, std::istream &in,
                                      std::ostream &out, unsigned seed);
};
