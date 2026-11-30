module gameio;
import <iostream>;
import <fstream>;
import <string>;
import <memory>;
import <stdexcept>;
import watopoly;

bool GameIO::save(const Game &g, const std::string &file) {
    std::ofstream f{file};
    if (!f) return false;
    const auto &players = g.getPlayers();
    int n = players.size();
    f << n << '\n';
    for (int i = 0; i < n; ++i) {
        const Player &p = *players[(g.currentIndex() + i) % n];
        f << p.getName() << ' ' << p.getPiece() << ' ' << p.getCups() << ' ' << p.getMoney()
          << ' ' << p.getPosition();
        if (p.isInLine()) {
            f << " 1 " << p.getTurnsInLine();
        } else if (p.getPosition() == Board::timsLine) {
            f << " 0";
        }
        f << '\n';
    }
    for (const Property *prop : g.getBoard().getProperties()) {
        f << prop->getName() << ' ' << (prop->getOwner() ? prop->getOwner()->getName() : "BANK")
          << ' ' << (prop->isMortgaged() ? -1 : prop->getImprovements()) << '\n';
    }
    return static_cast<bool>(f);
}

std::unique_ptr<Game> GameIO::load(const std::string &file, std::istream &in,
                                   std::ostream &out, unsigned seed) {
    std::ifstream f{file};
    if (!f) throw std::runtime_error{"cannot open " + file};
    auto game = std::make_unique<Game>(in, out, seed);
    int n = 0;
    if (!(f >> n) || n < 2 || n > 6) throw std::runtime_error{"bad number of players"};
    int totalCups = 0;
    for (int i = 0; i < n; ++i) {
        std::string name;
        char piece = 0;
        int cups = 0;
        int money = 0;
        int position = 0;
        if (!(f >> name >> piece >> cups >> money >> position)) {
            throw std::runtime_error{"bad player line"};
        }
        if (name == "BANK" || game->findPlayer(name)) throw std::runtime_error{"bad player name " + name};
        if (position < 0 || position >= game->getBoard().size() || position == 30) {
            throw std::runtime_error{"bad position for " + name};
        }
        Player &p = game->addPlayer(name, piece, money);
        p.setCups(cups);
        p.setPosition(position);
        totalCups += cups;
        if (position == Board::timsLine) {
            int inLine = 0;
            if (!(f >> inLine)) throw std::runtime_error{"bad DC Tims Line data for " + name};
            if (inLine == 1) {
                int turns = 0;
                if (!(f >> turns) || turns < 0 || turns > 2) {
                    throw std::runtime_error{"bad DC Tims Line data for " + name};
                }
                p.enterLine(turns);
            }
        }
    }
    if (totalCups > 4) throw std::runtime_error{"too many Roll Up the Rim cups"};
    for (Property *prop : game->getBoard().getProperties()) {
        std::string name;
        std::string owner;
        int improvements = 0;
        if (!(f >> name >> owner >> improvements) || name != prop->getName()) {
            throw std::runtime_error{"bad building line, expected " + prop->getName()};
        }
        if (owner != "BANK") {
            Player *p = game->findPlayer(owner);
            if (!p) throw std::runtime_error{"unknown owner " + owner};
            prop->transferTo(p);
        }
        if (improvements == -1) {
            prop->mortgage();
        } else if (improvements > 0) {
            Academic *a = game->getBoard().findAcademic(name);
            if (!a || improvements > 5) throw std::runtime_error{"bad improvements for " + name};
            a->setImprovements(improvements);
        }
    }
    return game;
}
