module watopoly;
import <iostream>;
import <string>;
import <vector>;
import <memory>;
import strutil;

void Game::improve(const std::string &property, bool buy) {
    Player &p = actor();
    Academic *a = board.findAcademic(property);
    if (!a) {
        out << property << " is not an academic building." << std::endl;
        return;
    }
    if (a->getOwner() != &p) {
        out << "You do not own " << property << "." << std::endl;
        return;
    }
    if (buy) {
        if (hasDebt()) {
            out << "You must settle what you owe first." << std::endl;
        } else if (!board.blockOf(*a).ownedEntirelyBy(&p)) {
            out << "You must own the whole " << a->getGroup() << " monopoly to improve "
                << property << "." << std::endl;
        } else if (a->isMortgaged()) {
            out << property << " is mortgaged." << std::endl;
        } else if (a->getImprovements() >= 5) {
            out << property << " already has 5 improvements." << std::endl;
        } else if (!p.canAfford(a->getImprovementCost())) {
            out << "You cannot afford an improvement ($" << a->getImprovementCost() << ")."
                << std::endl;
        } else {
            p.pay(a->getImprovementCost());
            a->buyImprovement();
            out << p.getName() << " buys an improvement on " << property << " for $"
                << a->getImprovementCost() << "." << std::endl;
            notifyObservers();
        }
        return;
    }
    if (a->getImprovements() == 0) {
        out << property << " has no improvements." << std::endl;
        return;
    }
    a->sellImprovement();
    p.receive(a->getImprovementCost() / 2);
    out << p.getName() << " sells an improvement on " << property << " for $"
        << a->getImprovementCost() / 2 << "." << std::endl;
    settleDebts();
    notifyObservers();
}

void Game::mortgage(const std::string &property) {
    Player &p = actor();
    Property *prop = board.findProperty(property);
    if (!prop || prop->getOwner() != &p) {
        out << "You do not own " << property << "." << std::endl;
    } else if (prop->isMortgaged()) {
        out << property << " is already mortgaged." << std::endl;
    } else if (prop->getImprovements() > 0) {
        out << "Sell the improvements on " << property << " first." << std::endl;
    } else {
        prop->mortgage();
        p.receive(prop->getCost() / 2);
        out << p.getName() << " mortgages " << property << " for $" << prop->getCost() / 2 << "."
            << std::endl;
        settleDebts();
        notifyObservers();
    }
}

void Game::unmortgage(const std::string &property) {
    Player &p = actor();
    Property *prop = board.findProperty(property);
    if (!prop || prop->getOwner() != &p) {
        out << "You do not own " << property << "." << std::endl;
        return;
    }
    int price = prop->getCost() * 6 / 10;
    if (!prop->isMortgaged()) {
        out << property << " is not mortgaged." << std::endl;
    } else if (hasDebt()) {
        out << "You must settle what you owe first." << std::endl;
    } else if (!p.canAfford(price)) {
        out << "You cannot afford to unmortgage " << property << " ($" << price << ")." << std::endl;
    } else {
        p.pay(price);
        prop->unmortgage();
        out << p.getName() << " unmortgages " << property << " for $" << price << "." << std::endl;
        notifyObservers();
    }
}

void Game::trade(const std::string &name, const std::string &give, const std::string &receive) {
    Player &p = actor();
    Player *other = findPlayer(name);
    if (!other || other == &p) {
        out << "There is no other player named " << name << "." << std::endl;
        return;
    }
    bool giveMoney = isNumber(give);
    bool receiveMoney = isNumber(receive);
    if (giveMoney && receiveMoney) {
        out << "Trade rejected: money cannot be traded for money." << std::endl;
        return;
    }
    Property *giveProp = nullptr;
    Property *receiveProp = nullptr;
    if (giveMoney) {
        if (!p.canAfford(toInt(give))) {
            out << "Trade rejected: you do not have $" << give << "." << std::endl;
            return;
        }
    } else {
        giveProp = board.findProperty(give);
        if (!giveProp || giveProp->getOwner() != &p) {
            out << "Trade rejected: you do not own " << give << "." << std::endl;
            return;
        }
    }
    if (receiveMoney) {
        if (!other->canAfford(toInt(receive))) {
            out << "Trade rejected: " << name << " does not have $" << receive << "." << std::endl;
            return;
        }
    } else {
        receiveProp = board.findProperty(receive);
        if (!receiveProp || receiveProp->getOwner() != other) {
            out << "Trade rejected: " << name << " does not own " << receive << "." << std::endl;
            return;
        }
    }
    for (Property *prop : {giveProp, receiveProp}) {
        Academic *a = prop ? board.findAcademic(prop->getName()) : nullptr;
        if (a && board.blockOf(*a).hasImprovements()) {
            out << "Trade rejected: the " << prop->getGroup() << " monopoly has improvements."
                << std::endl;
            return;
        }
    }
    std::string offer = name + ", " + p.getName() + " offers " + (giveMoney ? "$" : "") + give
                        + " for " + (receiveMoney ? "$" : "") + receive + ".";
    if (prompt(offer, {"accept", "reject"}) != "accept") {
        out << name << " rejects the trade." << std::endl;
        return;
    }
    if (giveMoney) {
        p.pay(toInt(give));
        other->receive(toInt(give));
    } else {
        giveProp->transferTo(other);
    }
    if (receiveMoney) {
        other->pay(toInt(receive));
        p.receive(toInt(receive));
    } else {
        receiveProp->transferTo(&p);
    }
    out << name << " accepts the trade." << std::endl;
    if (giveProp && giveProp->isMortgaged()) receiveMortgaged(*other, *giveProp);
    if (receiveProp && receiveProp->isMortgaged()) receiveMortgaged(p, *receiveProp);
    settleDebts();
    notifyObservers();
}

void Game::printAssets(const Player &p) {
    out << p.getName() << " (" << p.getPiece() << "): $" << p.getMoney() << ", "
        << p.getCups() << " Roll Up the Rim cup(s), on "
        << board.squareAt(p.getPosition()).getName();
    if (p.isInLine()) out << " (in line, turn " << p.getTurnsInLine() + 1 << ")";
    out << std::endl;
    for (const Property *prop : p.getProperties()) {
        out << "  " << prop->getName() << " [" << prop->getGroup() << "] $" << prop->getCost();
        if (prop->isMortgaged()) out << ", mortgaged";
        if (prop->getImprovements() > 0) out << ", improvements: " << prop->getImprovements();
        out << std::endl;
    }
}

void Game::showAssets() {
    printAssets(actor());
}

void Game::showAll() {
    for (const auto &p : players) printAssets(*p);
}
