module dice;
import <random>;
import <utility>;

Dice::Dice(unsigned seed) : engine{seed} {}

std::pair<int, int> Dice::roll() {
    first = randomInt(1, 6);
    second = randomInt(1, 6);
    return {first, second};
}

void Dice::set(int d1, int d2) {
    first = d1;
    second = d2;
}

int Dice::getFirst() const {
    return first;
}

int Dice::getSecond() const {
    return second;
}

int Dice::sum() const {
    return first + second;
}

bool Dice::isDoubles() const {
    return first == second;
}

int Dice::randomInt(int lo, int hi) {
    std::uniform_int_distribution<int> dist{lo, hi};
    return dist(engine);
}
