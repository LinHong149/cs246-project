import <iostream>;
import <string>;

// Entry point for Watopoly. Placeholder so the build works from the first commit;
// replace with real argument handling (-load <file>, -testing) and game setup.
int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        std::cout << "argument: " << arg << '\n';
    }
    std::cout << "Watopoly" << std::endl;
}
