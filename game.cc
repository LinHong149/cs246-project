export module watopoly:game;
import <iostream>;
import <string>;
import <vector>;
import <memory>;
import <deque>;
export import observer;
export import dice;
import :player;
import :square;
import :property;
import :board;

export class Game : public Subject {
    struct Debt {
        Player *debtor;
        Player *creditor;
        int amount;
    };

    std::istream &in;
    std::ostream &out;
    Board board;
    Dice dice;
    std::vector<std::unique_ptr<Player>> players;
    std::deque<Debt> debts;
    int current = 0;
    bool canRoll = true;
    int doubles = 0;
    bool inputClosed = false;
    bool won = false;

    bool readLine(std::string &line);
    bool mayRoll();
    void resolveRoll();
    void startTurn();
    void settleDebts();
    bool owes(const Player &p) const;
    bool removePlayer(Player &p);
    void receiveMortgaged(Player &p, Property &prop);
    void printAssets(const Player &p);

  public:
    Game(std::istream &in, std::ostream &out, unsigned seed);

    Player &addPlayer(const std::string &name, char piece, int money);
    Player *findPlayer(const std::string &name) const;
    Player &actor();
    int currentIndex() const;
    const std::vector<std::unique_ptr<Player>> &getPlayers() const;
    Board &getBoard();
    const Board &getBoard() const;
    Dice &getDice();
    const Dice &getDice() const;
    std::ostream &getOut();
    bool hasDebt() const;
    bool isOver() const;
    bool awardCupAllowed() const;

    void roll();
    void roll(int d1, int d2);
    void next();
    void payTimsFee();
    void useCup();
    void trade(const std::string &name, const std::string &give, const std::string &receive);
    void improve(const std::string &property, bool buy);
    void mortgage(const std::string &property);
    void unmortgage(const std::string &property);
    void bankrupt();
    void showAssets();
    void showAll();
    void save(const std::string &file);

    void movePlayer(Player &p, int steps);
    void sendToTims(Player &p);
    void charge(Player &debtor, Player *creditor, int amount);
    void offerPurchase(Player &p, Property &prop);
    void auction(Property &prop);
    std::string prompt(const std::string &question, const std::vector<std::string> &options);
};
