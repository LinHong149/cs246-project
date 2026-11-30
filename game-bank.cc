module watopoly;
import <iostream>;
import <string>;
import <vector>;
import <memory>;
import <deque>;
import strutil;

bool Game::owes(const Player &p) const {
    for (const Debt &d : debts) {
        if (d.debtor == &p) return true;
    }
    return false;
}

void Game::charge(Player &debtor, Player *creditor, int amount) {
    if (amount <= 0) return;
    std::string to = creditor ? creditor->getName() : "the Bank";
    if (!owes(debtor) && debtor.canAfford(amount)) {
        debtor.pay(amount);
        if (creditor) creditor->receive(amount);
        out << debtor.getName() << " pays $" << amount << " to " << to << "." << std::endl;
        return;
    }
    debts.push_back({&debtor, creditor, amount});
    out << debtor.getName() << " owes $" << amount << " to " << to << " but has $"
        << debtor.getMoney() << "." << std::endl;
    out << debtor.getName() << " can raise up to $" << debtor.maxRaisable()
        << " (mortgage, improve <property> sell, trade) or declare bankrupt." << std::endl;
}

void Game::settleDebts() {
    while (!debts.empty() && debts.front().debtor->canAfford(debts.front().amount)) {
        Debt d = debts.front();
        debts.pop_front();
        d.debtor->pay(d.amount);
        if (d.creditor) d.creditor->receive(d.amount);
        out << d.debtor->getName() << " pays $" << d.amount << " to "
            << (d.creditor ? d.creditor->getName() : "the Bank") << "." << std::endl;
    }
}

void Game::offerPurchase(Player &p, Property &prop) {
    if (!p.canAfford(prop.getCost())) {
        out << p.getName() << " cannot afford " << prop.getName() << " ($" << prop.getCost()
            << ")." << std::endl;
        auction(prop);
        return;
    }
    std::string answer = prompt(p.getName() + ", buy " + prop.getName() + " for $"
                                    + std::to_string(prop.getCost()) + "?",
                                {"yes", "no"});
    if (answer == "yes") {
        prop.buy(p);
        out << p.getName() << " buys " << prop.getName() << "." << std::endl;
    } else {
        auction(prop);
    }
}

void Game::auction(Property &prop) {
    out << "Auction for " << prop.getName() << "." << std::endl;
    std::vector<Player *> bidders;
    for (const auto &p : players) bidders.push_back(p.get());
    Player *high = nullptr;
    int bid = 0;
    std::size_t i = 0;
    while (!inputClosed && (bidders.size() > 1 || (bidders.size() == 1 && !high))) {
        if (i >= bidders.size()) i = 0;
        Player *b = bidders[i];
        out << b->getName() << " ($" << b->getMoney() << "), the current bid is $" << bid
            << ". Enter a higher bid or withdraw: ";
        std::string line;
        if (!readLine(line)) break;
        std::vector<std::string> words = splitWords(line);
        if (words.empty()) continue;
        if (words[0] == "withdraw" || words[0] == "w") {
            bidders.erase(bidders.begin() + i);
        } else if (!isNumber(words[0])) {
            out << "Enter an amount or withdraw." << std::endl;
        } else if (toInt(words[0]) <= bid) {
            out << "The bid must be higher than $" << bid << "." << std::endl;
        } else if (!b->canAfford(toInt(words[0]))) {
            out << b->getName() << " does not have that much money." << std::endl;
        } else {
            bid = toInt(words[0]);
            high = b;
            ++i;
        }
    }
    if (high) {
        high->pay(bid);
        prop.transferTo(high);
        out << high->getName() << " wins " << prop.getName() << " for $" << bid << "." << std::endl;
    } else {
        out << "Nobody bid, so " << prop.getName() << " stays unowned." << std::endl;
    }
}

void Game::receiveMortgaged(Player &p, Property &prop) {
    int fee = prop.getCost() / 10;
    int principal = prop.getCost() / 2;
    out << prop.getName() << " is mortgaged, so " << p.getName() << " owes a 10% fee." << std::endl;
    charge(p, nullptr, fee);
    if (owes(p) || !p.canAfford(principal)) return;
    std::string answer = prompt(p.getName() + ", unmortgage " + prop.getName() + " now for $"
                                    + std::to_string(principal) + "?",
                                {"yes", "no"});
    if (answer == "yes") {
        p.pay(principal);
        prop.unmortgage();
        out << p.getName() << " unmortgages " << prop.getName() << "." << std::endl;
    }
}

bool Game::removePlayer(Player &p) {
    std::erase_if(debts, [&p](const Debt &d) { return d.debtor == &p; });
    for (Debt &d : debts) {
        if (d.creditor == &p) d.creditor = nullptr;
    }
    int index = 0;
    while (players[index].get() != &p) ++index;
    bool wasCurrent = index == current;
    players.erase(players.begin() + index);
    if (index < current) --current;
    if (current >= static_cast<int>(players.size())) current = 0;
    if (players.size() == 1) {
        won = true;
        out << players[0]->getName() << " is the last student enrolled and wins the game!"
            << std::endl;
    }
    return wasCurrent;
}

void Game::bankrupt() {
    if (debts.empty()) {
        out << "You can only declare bankruptcy when you owe more than you have." << std::endl;
        return;
    }
    Debt d = debts.front();
    Player &loser = *d.debtor;
    std::vector<Property *> props = loser.getProperties();
    out << loser.getName() << " drops out of university." << std::endl;
    bool wasCurrent = false;
    if (d.creditor) {
        Player &winner = *d.creditor;
        for (Property *prop : props) loser.receive(prop->clearImprovements());
        winner.receive(loser.getMoney());
        winner.setCups(winner.getCups() + loser.getCups());
        for (Property *prop : props) prop->transferTo(&winner);
        out << winner.getName() << " receives all of " << loser.getName() << "'s assets." << std::endl;
        wasCurrent = removePlayer(loser);
        if (!won) {
            for (Property *prop : props) {
                if (prop->isMortgaged()) receiveMortgaged(winner, *prop);
            }
        }
    } else {
        for (Property *prop : props) {
            prop->reset();
            prop->transferTo(nullptr);
        }
        wasCurrent = removePlayer(loser);
        if (!won) {
            for (Property *prop : props) auction(*prop);
        }
    }
    if (!won) {
        settleDebts();
        if (wasCurrent) startTurn();
    }
    notifyObservers();
}
