import <iostream>;
import <string>;
import <vector>;
import <memory>;
import <random>;
import <stdexcept>;
import watopoly;
import textdisplay;
import gameio;
import interpreter;
import strutil;

void registerCommands(CommandInterpreter &ci, bool testing) {
    using Args = const std::vector<std::string> &;
    ci.addCommand("roll", [testing](Game &g, Args args) {
        if (args.empty()) {
            g.roll();
        } else if (testing && args.size() == 2 && isNumber(args[0]) && isNumber(args[1])) {
            g.roll(toInt(args[0]), toInt(args[1]));
        } else {
            g.getOut() << (testing ? "Usage: roll or roll <die1> <die2>" : "Usage: roll") << std::endl;
        }
    });
    ci.addCommand("next", [](Game &g, Args) { g.next(); });
    ci.addCommand("trade", [](Game &g, Args args) {
        if (args.size() == 3) g.trade(args[0], args[1], args[2]);
        else g.getOut() << "Usage: trade <name> <give> <receive>" << std::endl;
    });
    ci.addCommand("improve", [](Game &g, Args args) {
        if (args.size() == 2 && (args[1] == "buy" || args[1] == "sell")) {
            g.improve(args[0], args[1] == "buy");
        } else {
            g.getOut() << "Usage: improve <property> buy/sell" << std::endl;
        }
    });
    ci.addCommand("mortgage", [](Game &g, Args args) {
        if (args.size() == 1) g.mortgage(args[0]);
        else g.getOut() << "Usage: mortgage <property>" << std::endl;
    });
    ci.addCommand("unmortgage", [](Game &g, Args args) {
        if (args.size() == 1) g.unmortgage(args[0]);
        else g.getOut() << "Usage: unmortgage <property>" << std::endl;
    });
    ci.addCommand("bankrupt", [](Game &g, Args) { g.bankrupt(); });
    ci.addCommand("assets", [](Game &g, Args) { g.showAssets(); });
    ci.addCommand("all", [](Game &g, Args) { g.showAll(); });
    ci.addCommand("pay", [](Game &g, Args) { g.payTimsFee(); });
    ci.addCommand("cup", [](Game &g, Args) { g.useCup(); });
    ci.addCommand("board", [](Game &g, Args) { g.notifyObservers(); });
    ci.addCommand("save", [](Game &g, Args args) {
        if (args.size() != 1) {
            g.getOut() << "Usage: save <filename>" << std::endl;
        } else if (g.hasDebt()) {
            g.getOut() << "You cannot save while a payment is owed." << std::endl;
        } else if (GameIO::save(g, args[0])) {
            g.getOut() << "Game saved to " << args[0] << "." << std::endl;
        } else {
            g.getOut() << "Could not write to " << args[0] << "." << std::endl;
        }
    });
    ci.addCommand("help", [testing](Game &g, Args) {
        g.getOut() << "roll" << (testing ? " [<die1> <die2>]" : "") << ", next, "
                   << "trade <name> <give> <receive>, improve <property> buy/sell, "
                   << "mortgage <property>, unmortgage <property>, bankrupt, assets, all, "
                   << "pay, cup, board, save <filename>, quit" << std::endl;
    });
}

bool setupPlayers(Game &game, std::istream &in, std::ostream &out) {
    const std::string pieces = "GBDPS$LT";
    std::string line;
    int count = 0;
    while (count == 0) {
        out << "Number of players (2-6): ";
        if (!std::getline(in, line)) return false;
        std::vector<std::string> words = splitWords(line);
        if (words.size() == 1 && isNumber(words[0]) && toInt(words[0]) >= 2 && toInt(words[0]) <= 6) {
            count = toInt(words[0]);
        }
    }
    std::string used;
    for (int i = 1; i <= count; ++i) {
        std::string name;
        while (name.empty()) {
            out << "Player " << i << " name: ";
            if (!std::getline(in, line)) return false;
            std::vector<std::string> words = splitWords(line);
            if (words.size() != 1) {
                out << "A name must be a single word." << std::endl;
            } else if (words[0] == "BANK" || game.findPlayer(words[0])) {
                out << "That name is not available." << std::endl;
            } else {
                name = words[0];
            }
        }
        char piece = 0;
        while (piece == 0) {
            out << "Piece for " << name << " (G Goose, B GRT Bus, D Tim Hortons Doughnut, "
                << "P Professor, S Student, $ Money, L Laptop, T Pink tie): ";
            if (!std::getline(in, line)) return false;
            std::vector<std::string> words = splitWords(line);
            if (words.size() != 1 || words[0].size() != 1
                || pieces.find(words[0][0]) == std::string::npos) {
                out << "Choose one of G B D P S $ L T." << std::endl;
            } else if (used.find(words[0][0]) != std::string::npos) {
                out << "That piece is already taken." << std::endl;
            } else {
                piece = words[0][0];
            }
        }
        used += piece;
        game.addPlayer(name, piece, 1500);
    }
    return true;
}

int main(int argc, char *argv[]) {
    bool testing = false;
    std::string loadFile;
    unsigned seed = std::random_device{}();
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-testing") {
            testing = true;
        } else if (arg == "-load" && i + 1 < argc) {
            loadFile = argv[++i];
        } else if (arg == "-seed" && i + 1 < argc && isNumber(argv[i + 1])) {
            seed = toInt(argv[++i]);
        } else {
            std::cerr << "Usage: " << argv[0] << " [-load <file>] [-testing] [-seed <n>]" << std::endl;
            return 1;
        }
    }

    std::unique_ptr<Game> game;
    if (loadFile.empty()) {
        game = std::make_unique<Game>(std::cin, std::cout, seed);
        if (!setupPlayers(*game, std::cin, std::cout)) return 0;
    } else {
        try {
            game = GameIO::load(loadFile, std::cin, std::cout, seed);
        } catch (const std::runtime_error &e) {
            std::cerr << "Could not load " << loadFile << ": " << e.what() << std::endl;
            return 1;
        }
    }

    TextDisplay display{*game, std::cout};
    game->attach(&display);
    std::cout << display;

    CommandInterpreter interpreter{*game, std::cout};
    registerCommands(interpreter, testing);
    interpreter.run(std::cin);
}
