module interpreter;
import <iostream>;
import <string>;
import <vector>;
import <map>;
import <functional>;
import watopoly;
import strutil;

CommandInterpreter::CommandInterpreter(Game &game, std::ostream &out) : game{game}, out{out} {}

void CommandInterpreter::addCommand(const std::string &name, Action action) {
    commands[name] = action;
}

void CommandInterpreter::rename(const std::string &oldName, const std::string &newName) {
    auto it = commands.find(oldName);
    if (it == commands.end()) return;
    Action action = it->second;
    commands.erase(it);
    commands[newName] = action;
}

void CommandInterpreter::run(std::istream &in) {
    std::string line;
    while (!game.isOver()) {
        const Player &p = game.actor();
        out << p.getName() << " ($" << p.getMoney() << ") > ";
        if (!std::getline(in, line)) break;
        std::vector<std::string> words = splitWords(line);
        if (words.empty()) continue;
        if (words[0] == "quit") break;
        auto it = commands.find(words[0]);
        if (it == commands.end()) {
            out << "Unknown command " << words[0] << ". Type help for the list of commands."
                << std::endl;
            continue;
        }
        words.erase(words.begin());
        it->second(game, words);
    }
}
