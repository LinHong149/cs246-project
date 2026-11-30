module watopoly;
import <string>;
import <vector>;
import <memory>;

namespace {
struct AcademicData {
    std::string name;
    std::string block;
    int cost;
    int improvementCost;
    std::vector<int> tuition;
};

const std::vector<AcademicData> academicData = {
    {"AL", "Arts1", 40, 50, {2, 10, 30, 90, 160, 250}},
    {"ML", "Arts1", 60, 50, {4, 20, 60, 180, 320, 450}},
    {"ECH", "Arts2", 100, 50, {6, 30, 90, 270, 400, 550}},
    {"PAS", "Arts2", 100, 50, {6, 30, 90, 270, 400, 550}},
    {"HH", "Arts2", 120, 50, {8, 40, 100, 300, 450, 600}},
    {"RCH", "Eng", 140, 100, {10, 50, 150, 450, 625, 750}},
    {"DWE", "Eng", 140, 100, {10, 50, 150, 450, 625, 750}},
    {"CPH", "Eng", 160, 100, {12, 60, 180, 500, 700, 900}},
    {"LHI", "Health", 180, 100, {14, 70, 200, 550, 750, 950}},
    {"BMH", "Health", 180, 100, {14, 70, 200, 550, 750, 950}},
    {"OPT", "Health", 200, 100, {16, 80, 220, 600, 800, 1000}},
    {"EV1", "Env", 220, 150, {18, 90, 250, 700, 875, 1050}},
    {"EV2", "Env", 220, 150, {18, 90, 250, 700, 875, 1050}},
    {"EV3", "Env", 240, 150, {20, 100, 300, 750, 925, 1100}},
    {"PHYS", "Sci1", 260, 150, {22, 110, 330, 800, 975, 1150}},
    {"B1", "Sci1", 260, 150, {22, 110, 330, 800, 975, 1150}},
    {"B2", "Sci1", 280, 150, {24, 120, 360, 850, 1025, 1200}},
    {"EIT", "Sci2", 300, 200, {26, 130, 390, 900, 1100, 1275}},
    {"ESC", "Sci2", 300, 200, {26, 130, 390, 900, 1100, 1275}},
    {"C2", "Sci2", 320, 200, {28, 150, 450, 1000, 1200, 1400}},
    {"MC", "Math", 350, 200, {35, 175, 500, 1100, 1300, 1500}},
    {"DC", "Math", 400, 200, {50, 200, 600, 1400, 1700, 2000}},
};
}

MonopolyBlock *Board::blockNamed(const std::string &name) {
    for (auto &b : blocks) {
        if (b->getName() == name) return b.get();
    }
    blocks.push_back(std::make_unique<MonopolyBlock>(name));
    return blocks.back().get();
}

void Board::addAcademic(const std::string &name) {
    for (const AcademicData &d : academicData) {
        if (d.name != name) continue;
        auto a = std::make_unique<Academic>(d.name, d.block, d.cost, d.improvementCost, d.tuition);
        MonopolyBlock *block = blockNamed(d.block);
        block->add(a.get());
        academics.push_back(a.get());
        addProperty(std::move(a));
    }
}

void Board::addProperty(std::unique_ptr<Property> p) {
    properties.push_back(p.get());
    squares.push_back(std::move(p));
}

Board::Board() {
    squares.push_back(std::make_unique<CollectOSAP>());
    addAcademic("AL");
    squares.push_back(std::make_unique<SLC>());
    addAcademic("ML");
    squares.push_back(std::make_unique<TuitionSquare>());
    addProperty(std::make_unique<Residence>("MKV"));
    addAcademic("ECH");
    squares.push_back(std::make_unique<NeedlesHall>());
    addAcademic("PAS");
    addAcademic("HH");
    auto line = std::make_unique<DCTimsLine>();
    tims = line.get();
    squares.push_back(std::move(line));
    addAcademic("RCH");
    addProperty(std::make_unique<Gym>("PAC"));
    addAcademic("DWE");
    addAcademic("CPH");
    addProperty(std::make_unique<Residence>("UWP"));
    addAcademic("LHI");
    squares.push_back(std::make_unique<SLC>());
    addAcademic("BMH");
    addAcademic("OPT");
    squares.push_back(std::make_unique<GooseNesting>());
    addAcademic("EV1");
    squares.push_back(std::make_unique<NeedlesHall>());
    addAcademic("EV2");
    addAcademic("EV3");
    addProperty(std::make_unique<Residence>("V1"));
    addAcademic("PHYS");
    addAcademic("B1");
    addProperty(std::make_unique<Gym>("CIF"));
    addAcademic("B2");
    squares.push_back(std::make_unique<GoToTims>());
    addAcademic("EIT");
    addAcademic("ESC");
    squares.push_back(std::make_unique<SLC>());
    addAcademic("C2");
    addProperty(std::make_unique<Residence>("REV"));
    squares.push_back(std::make_unique<NeedlesHall>());
    addAcademic("MC");
    squares.push_back(std::make_unique<CoopFee>());
    addAcademic("DC");
}

int Board::size() const {
    return squares.size();
}

Square &Board::squareAt(int i) {
    return *squares[i];
}

const Square &Board::squareAt(int i) const {
    return *squares[i];
}

Property *Board::findProperty(const std::string &name) const {
    for (Property *p : properties) {
        if (p->getName() == name) return p;
    }
    return nullptr;
}

Academic *Board::findAcademic(const std::string &name) const {
    for (Academic *a : academics) {
        if (a->getName() == name) return a;
    }
    return nullptr;
}

const std::vector<Property *> &Board::getProperties() const {
    return properties;
}

MonopolyBlock &Board::blockOf(const Academic &a) const {
    for (const auto &b : blocks) {
        if (b->contains(a)) return *b;
    }
    return *blocks.front();
}

DCTimsLine &Board::getTimsLine() const {
    return *tims;
}

int Board::distance(int from, int to) const {
    int n = size();
    int steps = ((to - from) % n + n) % n;
    return steps == 0 ? n : steps;
}
