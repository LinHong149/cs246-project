module watopoly;
import <string>;
import <vector>;

Player::Player(const std::string &name, char piece, int money)
    : name{name}, piece{piece}, money{money} {}

const std::string &Player::getName() const {
    return name;
}

char Player::getPiece() const {
    return piece;
}

int Player::getMoney() const {
    return money;
}

int Player::getPosition() const {
    return position;
}

void Player::setPosition(int pos) {
    position = pos;
}

int Player::getCups() const {
    return cups;
}

void Player::setCups(int n) {
    cups = n;
}

bool Player::isInLine() const {
    return inLine;
}

int Player::getTurnsInLine() const {
    return turnsInLine;
}

void Player::enterLine(int turns) {
    inLine = true;
    turnsInLine = turns;
}

void Player::waitInLine() {
    ++turnsInLine;
}

void Player::leaveLine() {
    inLine = false;
    turnsInLine = 0;
}

void Player::pay(int amount) {
    money -= amount;
}

void Player::receive(int amount) {
    money += amount;
}

bool Player::canAfford(int amount) const {
    return money >= amount;
}

int Player::netWorth() const {
    int total = money;
    for (const Property *p : properties) total += p->worth();
    return total;
}

int Player::maxRaisable() const {
    int total = money;
    for (const Property *p : properties) total += p->raisable();
    return total;
}

const std::vector<Property *> &Player::getProperties() const {
    return properties;
}

void Player::addProperty(Property *p) {
    properties.push_back(p);
}

void Player::removeProperty(Property *p) {
    std::erase(properties, p);
}

int Player::countInGroup(const std::string &group) const {
    int count = 0;
    for (const Property *p : properties) {
        if (p->getGroup() == group) ++count;
    }
    return count;
}
