export module gameio;
import <iostream>;
import <string>;
import <memory>;
import watopoly;

export class GameIO {
  public:
    static bool save(const Game &g, const std::string &file);
    static std::unique_ptr<Game> load(const std::string &file, std::istream &in,
                                      std::ostream &out, unsigned seed);
};
