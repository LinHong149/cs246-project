module watopoly;
import <iostream>;
import <string>;
import <vector>;

Property::Property(const std::string &name, const std::string &group, int cost)
    : Square{name}, group{group}, cost{cost} {}

void Property::onLand(Player &p, Game &g) {
    std::ostream &out = g.getOut();
    if (!owner) {
        g.offerPurchase(p, *this);
    } else if (owner == &p) {
        out << p.getName() << " owns " << getName() << "." << std::endl;
    } else if (mortgaged) {
        out << getName() << " is mortgaged, so nothing is owed." << std::endl;
    } else {
        int amount = rent(g);
        out << getName() << " is owned by " << owner->getName() << "." << std::endl;
        g.charge(p, owner, amount);
    }
}

void Property::buy(Player &p) {
    p.pay(cost);
    transferTo(&p);
}

void Property::transferTo(Player *newOwner) {
    if (owner) owner->removeProperty(this);
    owner = newOwner;
    if (owner) owner->addProperty(this);
}

void Property::mortgage() {
    mortgaged = true;
}

void Property::unmortgage() {
    mortgaged = false;
}

int Property::worth() const {
    return cost;
}

int Property::raisable() const {
    return mortgaged ? 0 : cost / 2;
}

int Property::getImprovements() const {
    return 0;
}

int Property::clearImprovements() {
    return 0;
}

bool Property::tradable() const {
    return true;
}

void Property::reset() {
    mortgaged = false;
}

const std::string &Property::getGroup() const {
    return group;
}

int Property::getCost() const {
    return cost;
}

Player *Property::getOwner() const {
    return owner;
}

bool Property::isMortgaged() const {
    return mortgaged;
}

MonopolyBlock::MonopolyBlock(const std::string &name) : name{name} {}

const std::string &MonopolyBlock::getName() const {
    return name;
}

void MonopolyBlock::add(Academic *a) {
    members.push_back(a);
}

bool MonopolyBlock::ownedEntirelyBy(const Player *p) const {
    if (!p) return false;
    for (const Academic *a : members) {
        if (a->getOwner() != p) return false;
    }
    return true;
}

bool MonopolyBlock::hasImprovements() const {
    for (const Academic *a : members) {
        if (a->getImprovements() > 0) return true;
    }
    return false;
}

Academic::Academic(const std::string &name, const std::string &group, int cost,
                   int improvementCost, const std::vector<int> &tuition)
    : Property{name, group, cost}, improvementCost{improvementCost}, tuition{tuition} {}

void Academic::setBlock(const MonopolyBlock *b) {
    block = b;
}

const MonopolyBlock &Academic::getBlock() const {
    return *block;
}

int Academic::rent(const Game &) const {
    if (improvements > 0) return tuition[improvements];
    if (block->ownedEntirelyBy(getOwner())) return 2 * tuition[0];
    return tuition[0];
}

void Academic::buyImprovement() {
    ++improvements;
}

void Academic::sellImprovement() {
    --improvements;
}

void Academic::setImprovements(int n) {
    improvements = n;
}

int Academic::getImprovementCost() const {
    return improvementCost;
}

int Academic::getImprovements() const {
    return improvements;
}

int Academic::clearImprovements() {
    int refund = improvements * improvementCost / 2;
    improvements = 0;
    return refund;
}

bool Academic::tradable() const {
    return !block->hasImprovements();
}

void Academic::reset() {
    improvements = 0;
    Property::reset();
}

int Academic::worth() const {
    return Property::worth() + improvements * improvementCost;
}

int Academic::raisable() const {
    return Property::raisable() + improvements * improvementCost / 2;
}

std::vector<std::string> Academic::displayLines() const {
    return {std::string(improvements, 'I'), "-------", getName()};
}

Residence::Residence(const std::string &name) : Property{name, "Residence", 200} {}

int Residence::rent(const Game &) const {
    int owned = getOwner()->countInGroup(getGroup());
    if (owned >= 4) return 200;
    if (owned == 3) return 100;
    if (owned == 2) return 50;
    return 25;
}

Gym::Gym(const std::string &name) : Property{name, "Gym", 150} {}

int Gym::rent(const Game &g) const {
    int owned = getOwner()->countInGroup(getGroup());
    return (owned >= 2 ? 10 : 4) * g.getDice().sum();
}
