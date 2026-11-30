export module dice;
import <random>;
import <utility>;

export class Dice {
    std::mt19937 engine;
    int first = 0;
    int second = 0;

  public:
    explicit Dice(unsigned seed);
    std::pair<int, int> roll();
    void set(int d1, int d2);
    int getFirst() const;
    int getSecond() const;
    int sum() const;
    bool isDoubles() const;
    int randomInt(int lo, int hi);
};
