export module watopoly:squares;
import :player;
import :square;

export class CollectOSAP : public Square {
  public:
    CollectOSAP();
    void onLand(Player &p, Game &g) override;
    void onPass(Player &p, Game &g) override;
};

export class DCTimsLine : public Square {
  public:
    DCTimsLine();
    void onLand(Player &p, Game &g) override;
    void attemptLeave(Player &p, Game &g);
};

export class GoToTims : public Square {
  public:
    GoToTims();
    void onLand(Player &p, Game &g) override;
};

export class GooseNesting : public Square {
  public:
    GooseNesting();
    void onLand(Player &p, Game &g) override;
};

export class TuitionSquare : public Square {
  public:
    TuitionSquare();
    void onLand(Player &p, Game &g) override;
};

export class CoopFee : public Square {
  public:
    CoopFee();
    void onLand(Player &p, Game &g) override;
};

export class SLC : public Square {
  public:
    SLC();
    void onLand(Player &p, Game &g) override;
};

export class NeedlesHall : public Square {
  public:
    NeedlesHall();
    void onLand(Player &p, Game &g) override;
};
