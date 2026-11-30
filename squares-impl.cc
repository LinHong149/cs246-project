module watopoly;
import <iostream>;
import <string>;
import <vector>;

CollectOSAP::CollectOSAP() : Square{"COLLECT OSAP"} {}

void CollectOSAP::onLand(Player &p, Game &g) {
    p.receive(200);
    g.getOut() << p.getName() << " collects $200 from OSAP." << std::endl;
}

void CollectOSAP::onPass(Player &p, Game &g) {
    onLand(p, g);
}

DCTimsLine::DCTimsLine() : Square{"DC Tims Line"} {}

void DCTimsLine::onLand(Player &p, Game &g) {
    g.getOut() << p.getName() << " is just passing by the DC Tims Line." << std::endl;
}

void DCTimsLine::attemptLeave(Player &p, Game &g) {
    std::ostream &out = g.getOut();
    const Dice &dice = g.getDice();
    if (dice.isDoubles()) {
        out << "Doubles! " << p.getName() << " leaves the DC Tims Line." << std::endl;
        p.leaveLine();
        g.movePlayer(p, dice.sum());
    } else if (p.getTurnsInLine() >= 2) {
        out << "This is " << p.getName() << "'s third turn in the DC Tims Line, so they must leave."
            << std::endl;
        bool cup = false;
        if (p.getCups() > 0) {
            cup = g.prompt("Use a Roll Up the Rim cup instead of paying $50?", {"yes", "no"}) == "yes";
        }
        if (cup) {
            p.setCups(p.getCups() - 1);
            out << p.getName() << " uses a Roll Up the Rim cup." << std::endl;
        } else {
            g.charge(p, nullptr, 50);
        }
        p.leaveLine();
        g.movePlayer(p, dice.sum());
    } else {
        p.waitInLine();
        out << p.getName() << " stays in the DC Tims Line." << std::endl;
    }
}

GoToTims::GoToTims() : Square{"GO TO TIMS"} {}

void GoToTims::onLand(Player &p, Game &g) {
    g.sendToTims(p);
}

GooseNesting::GooseNesting() : Square{"Goose Nesting"} {}

void GooseNesting::onLand(Player &p, Game &g) {
    g.getOut() << p.getName() << " is attacked by a flock of nesting geese." << std::endl;
}

TuitionSquare::TuitionSquare() : Square{"TUITION"} {}

void TuitionSquare::onLand(Player &p, Game &g) {
    std::string choice = g.prompt(
        p.getName() + ", pay $300 tuition or 10% of your total worth?", {"300", "10%"});
    int amount = 300;
    if (choice == "10%") {
        amount = p.netWorth() / 10;
        g.getOut() << "10% of " << p.getName() << "'s total worth is $" << amount << "." << std::endl;
    }
    g.charge(p, nullptr, amount);
}

CoopFee::CoopFee() : Square{"COOP FEE"} {}

void CoopFee::onLand(Player &p, Game &g) {
    g.getOut() << p.getName() << " must pay the $150 coop fee." << std::endl;
    g.charge(p, nullptr, 150);
}

namespace {
bool winsCup(Player &p, Game &g) {
    if (!g.awardCupAllowed() || g.getDice().randomInt(1, 100) != 1) return false;
    p.setCups(p.getCups() + 1);
    g.getOut() << p.getName() << " wins a Roll Up the Rim cup!" << std::endl;
    return true;
}
}

SLC::SLC() : Square{"SLC"} {}

void SLC::onLand(Player &p, Game &g) {
    if (winsCup(p, g)) return;
    std::ostream &out = g.getOut();
    int r = g.getDice().randomInt(1, 24);
    if (r == 23) {
        out << "SLC: go to the DC Tims Line." << std::endl;
        g.sendToTims(p);
        return;
    }
    if (r == 24) {
        out << "SLC: advance to Collect OSAP." << std::endl;
        g.movePlayer(p, g.getBoard().distance(p.getPosition(), 0));
        return;
    }
    int steps = 3;
    if (r <= 3) steps = -3;
    else if (r <= 7) steps = -2;
    else if (r <= 11) steps = -1;
    else if (r <= 14) steps = 1;
    else if (r <= 18) steps = 2;
    out << "SLC: move " << (steps < 0 ? "back " : "forward ") << (steps < 0 ? -steps : steps)
        << "." << std::endl;
    g.movePlayer(p, steps);
}

NeedlesHall::NeedlesHall() : Square{"NEEDLES HALL"} {}

void NeedlesHall::onLand(Player &p, Game &g) {
    if (winsCup(p, g)) return;
    std::ostream &out = g.getOut();
    int r = g.getDice().randomInt(1, 18);
    int change = 200;
    if (r <= 1) change = -200;
    else if (r <= 3) change = -100;
    else if (r <= 6) change = -50;
    else if (r <= 12) change = 25;
    else if (r <= 15) change = 50;
    else if (r <= 17) change = 100;
    if (change > 0) {
        p.receive(change);
        out << "Needles Hall: " << p.getName() << " gains $" << change << "." << std::endl;
    } else {
        out << "Needles Hall: " << p.getName() << " loses $" << -change << "." << std::endl;
        g.charge(p, nullptr, -change);
    }
}
