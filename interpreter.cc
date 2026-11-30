export module interpreter;
import <iostream>;
import <string>;
import <vector>;
import <map>;
import <functional>;
import watopoly;

export class CommandInterpreter {
  public:
    using Action = std::function<void(Game &, const std::vector<std::string> &)>;

  private:
    Game &game;
    std::ostream &out;
    std::map<std::string, Action> commands;

  public:
    CommandInterpreter(Game &game, std::ostream &out);
    void addCommand(const std::string &name, Action action);
    void rename(const std::string &oldName, const std::string &newName);
    void run(std::istream &in);
};
