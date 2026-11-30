export module textdisplay;
import <iostream>;
import <string>;
import <vector>;
import observer;
import watopoly;

export class TextDisplay : public Observer {
    const Game &game;
    std::ostream &out;

    std::vector<std::string> cell(int position) const;

  public:
    TextDisplay(const Game &game, std::ostream &out);
    void notify(Subject &s) override;
    void print(std::ostream &os) const;
};

export std::ostream &operator<<(std::ostream &os, const TextDisplay &display);
