module watopoly;
import <iostream>;
import <string>;
import <vector>;
import <memory>;
import strutil;

Game::Game(std::istream &in, std::ostream &out, unsigned seed)
    : in{in}, out{out}, dice{seed} {}

Player &Game::addPlayer(const std::string &name, char piece, int money) {
    players.push_back(std::make_unique<Player>(name, piece, money));
    return *players.back();
}

Player *Game::findPlayer(const std::string &name) const {
    for (const auto &p : players) {
        if (p->getName() == name) return p.get();
    }
    return nullptr;
}

Player &Game::actor() {
    return debts.empty() ? *players[current] : *debts.front().debtor;
}

int Game::currentIndex() const {
    return current;
}

const std::vector<std::unique_ptr<Player>> &Game::getPlayers() const {
    return players;
}

Board &Game::getBoard() {
    return board;
}

const Board &Game::getBoard() const {
    return board;
}

Dice &Game::getDice() {
    return dice;
}

const Dice &Game::getDice() const {
    return dice;
}

std::ostream &Game::getOut() {
    return out;
}

bool Game::hasDebt() const {
    return !debts.empty();
}

bool Game::isOver() const {
    return won || inputClosed;
}

bool Game::awardCupAllowed() const {
    int total = 0;
    for (const auto &p : players) total += p->getCups();
    return total < 4;
}

bool Game::readLine(std::string &line) {
    if (!std::getline(in, line)) {
        inputClosed = true;
        return false;
    }
    return true;
}

std::string Game::prompt(const std::string &question, const std::vector<std::string> &options) {
    while (true) {
        out << question << " (";
        for (std::size_t i = 0; i < options.size(); ++i) {
            out << (i ? "/" : "") << options[i];
        }
        out << "): ";
        std::string line;
        if (!readLine(line)) return "";
        std::vector<std::string> words = splitWords(line);
        if (!words.empty()) {
            for (const std::string &o : options) {
                if (words[0] == o || (words[0].size() == 1 && words[0][0] == o[0])) return o;
            }
        }
        out << "That is not one of the choices." << std::endl;
    }
}

bool Game::mayRoll() {
    if (hasDebt()) {
        out << "You must settle what you owe before rolling." << std::endl;
        return false;
    }
    if (!canRoll) {
        out << "You cannot roll again this turn. Use next to end your turn." << std::endl;
        return false;
    }
    return true;
}

void Game::roll() {
    if (!mayRoll()) return;
    dice.roll();
    resolveRoll();
}

void Game::roll(int d1, int d2) {
    if (!mayRoll()) return;
    dice.set(d1, d2);
    resolveRoll();
}

void Game::resolveRoll() {
    Player &p = *players[current];
    out << p.getName() << " rolls " << dice.getFirst() << " and " << dice.getSecond() << "."
        << std::endl;
    canRoll = false;
    if (p.isInLine()) {
        if (dice.isDoubles()) {
            out << "Doubles! " << p.getName() << " leaves the DC Tims Line." << std::endl;
            p.leaveLine();
            movePlayer(p, dice.sum());
        } else if (p.getTurnsInLine() >= 2) {
            out << "This is " << p.getName() << "'s third turn in the DC Tims Line, so they must leave."
                << std::endl;
            bool cup = false;
            if (p.getCups() > 0) {
                cup = prompt("Use a Roll Up the Rim cup instead of paying $50?", {"yes", "no"}) == "yes";
            }
            if (cup) {
                p.setCups(p.getCups() - 1);
                out << p.getName() << " uses a Roll Up the Rim cup." << std::endl;
            } else {
                charge(p, nullptr, 50);
            }
            p.leaveLine();
            movePlayer(p, dice.sum());
        } else {
            p.waitInLine();
            out << p.getName() << " stays in the DC Tims Line." << std::endl;
        }
    } else if (dice.isDoubles()) {
        ++doubles;
        if (doubles == 3) {
            out << "Three doubles in a row!" << std::endl;
            sendToTims(p);
        } else {
            movePlayer(p, dice.sum());
            if (!p.isInLine()) {
                canRoll = true;
                out << "Doubles! " << p.getName() << " rolls again." << std::endl;
            }
        }
    } else {
        movePlayer(p, dice.sum());
    }
    notifyObservers();
}

void Game::movePlayer(Player &p, int steps) {
    int n = board.size();
    int pos = p.getPosition();
    if (steps > 0) {
        for (int i = 1; i < steps; ++i) {
            pos = (pos + 1) % n;
            board.squareAt(pos).onPass(p, *this);
        }
        pos = (pos + 1) % n;
    } else {
        pos = ((pos + steps) % n + n) % n;
    }
    p.setPosition(pos);
    Square &square = board.squareAt(pos);
    out << p.getName() << " lands on " << square.getName() << "." << std::endl;
    square.onLand(p, *this);
}

void Game::sendToTims(Player &p) {
    p.setPosition(Board::timsLine);
    p.enterLine();
    if (&p == players[current].get()) canRoll = false;
    out << p.getName() << " is sent to the DC Tims Line." << std::endl;
}

void Game::startTurn() {
    canRoll = true;
    doubles = 0;
    Player &p = *players[current];
    out << "It is " << p.getName() << "'s turn." << std::endl;
    if (p.isInLine()) {
        out << p.getName() << " is in the DC Tims Line: roll for doubles, pay $50 (pay) or use a cup (cup)."
            << std::endl;
    }
}

void Game::next() {
    if (hasDebt()) {
        out << "You must settle what you owe before ending your turn." << std::endl;
        return;
    }
    if (canRoll) {
        out << "You must roll before ending your turn." << std::endl;
        return;
    }
    current = (current + 1) % players.size();
    startTurn();
    notifyObservers();
}

void Game::payTimsFee() {
    Player &p = *players[current];
    if (hasDebt() || !p.isInLine() || !canRoll) {
        out << "You can only pay to leave the DC Tims Line before rolling while you are in it."
            << std::endl;
        return;
    }
    if (!p.canAfford(50)) {
        out << "You do not have $50." << std::endl;
        return;
    }
    p.pay(50);
    p.leaveLine();
    out << p.getName() << " pays $50 and leaves the DC Tims Line." << std::endl;
    notifyObservers();
}

void Game::useCup() {
    Player &p = *players[current];
    if (hasDebt() || !p.isInLine() || !canRoll) {
        out << "You can only use a cup before rolling while you are in the DC Tims Line."
            << std::endl;
        return;
    }
    if (p.getCups() == 0) {
        out << "You do not have a Roll Up the Rim cup." << std::endl;
        return;
    }
    p.setCups(p.getCups() - 1);
    p.leaveLine();
    out << p.getName() << " uses a Roll Up the Rim cup and leaves the DC Tims Line." << std::endl;
    notifyObservers();
}
