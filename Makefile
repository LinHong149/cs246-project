# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs the watopoly executable
# make run ARGS="x y z": compiles and runs, passing x y z as command-line arguments
#                        (e.g. make run ARGS="-load game.txt" or ARGS="-testing")
# make clean:            removes compiled modules and the executable

# Target executable (required name for Marmoset)
TARGET = watopoly

# Source files, IN DEPENDENCY ORDER: a module's interface (.cc with "export module")
# must come before its implementation file and before any file that imports it.
# main.cc goes last.
SRC = strutil.cc observer.cc observer-impl.cc dice.cc dice-impl.cc \
      player.cc square.cc property.cc squares.cc board.cc game.cc gameio.cc watopoly.cc \
      player-impl.cc square-impl.cc property-impl.cc squares-impl.cc board-impl.cc \
      game-impl.cc game-bank.cc game-assets.cc gameio-impl.cc \
      textdisplay.cc textdisplay-impl.cc \
      interpreter.cc interpreter-impl.cc main.cc

# System headers used anywhere in the project (each one is "import <name>;" in the code).
# Add to this list whenever someone imports a new standard header, then run make clean.
MODULES = iostream string vector map memory fstream sstream random utility deque functional stdexcept

ARGS =

# =============================================================================

COMP = g++-15.2.0
COMPFLAGS = -fno-elide-constructors -Wall -std=c++20 -fmodules-ts -Werror=vla
MODULEDIR = gcm.cache

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR)
	$(COMP) $(COMPFLAGS) -g $(SRC) -o $@

$(MODULEDIR):
	$(COMP) $(COMPFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -rf $(TARGET) $(MODULEDIR)

.PHONY: all run clean
