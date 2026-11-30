export module watopoly:property;
import <string>;
import <vector>;
import :square;

export class Property : public Square {
    std::string group;
    int cost;
    Player *owner = nullptr;
    bool mortgaged = false;

  public:
    Property(const std::string &name, const std::string &group, int cost);
    void onLand(Player &p, Game &g) override;
    virtual int rent(const Game &g) const = 0;
    void buy(Player &p);
    void transferTo(Player *newOwner);
    void mortgage();
    void unmortgage();
    virtual int worth() const;
    virtual int raisable() const;
    virtual int getImprovements() const;
    virtual int clearImprovements();
    virtual bool tradable() const;
    virtual void reset();
    const std::string &getGroup() const;
    int getCost() const;
    Player *getOwner() const;
    bool isMortgaged() const;
};

export class Academic;

export class MonopolyBlock {
    std::string name;
    std::vector<Academic *> members;

  public:
    explicit MonopolyBlock(const std::string &name);
    const std::string &getName() const;
    void add(Academic *a);
    bool ownedEntirelyBy(const Player *p) const;
    bool hasImprovements() const;
};

export class Academic : public Property {
    int improvementCost;
    std::vector<int> tuition;
    int improvements = 0;
    const MonopolyBlock *block = nullptr;

  public:
    Academic(const std::string &name, const std::string &group, int cost,
             int improvementCost, const std::vector<int> &tuition);
    void setBlock(const MonopolyBlock *b);
    const MonopolyBlock &getBlock() const;
    int rent(const Game &g) const override;
    void buyImprovement();
    void sellImprovement();
    void setImprovements(int n);
    int getImprovementCost() const;
    int getImprovements() const override;
    int clearImprovements() override;
    bool tradable() const override;
    void reset() override;
    int worth() const override;
    int raisable() const override;
    std::vector<std::string> displayLines() const override;
};

export class Residence : public Property {
  public:
    explicit Residence(const std::string &name);
    int rent(const Game &g) const override;
};

export class Gym : public Property {
  public:
    explicit Gym(const std::string &name);
    int rent(const Game &g) const override;
};
