export module watopoly:player;
import <string>;
import <vector>;

export class Property;

export class Player {
    std::string name;
    char piece;
    int money;
    int position = 0;
    int cups = 0;
    bool inLine = false;
    int turnsInLine = 0;
    std::vector<Property *> properties;

  public:
    Player(const std::string &name, char piece, int money);
    const std::string &getName() const;
    char getPiece() const;
    int getMoney() const;
    int getPosition() const;
    void setPosition(int pos);
    int getCups() const;
    void setCups(int n);
    bool isInLine() const;
    int getTurnsInLine() const;
    void enterLine(int turns = 0);
    void waitInLine();
    void leaveLine();
    void pay(int amount);
    void receive(int amount);
    bool canAfford(int amount) const;
    int netWorth() const;
    int maxRaisable() const;
    const std::vector<Property *> &getProperties() const;
    void addProperty(Property *p);
    void removeProperty(Property *p);
    int countInGroup(const std::string &group) const;
};
