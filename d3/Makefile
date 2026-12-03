# Xcode 26.4's linker (/usr/bin/ld, ld-1266.8) cannot read the newer
# Command Line Tools 27.2 SDK stubs (they contain the arm64e.x1 arch).
# Use the matching linker shipped with the installed Command Line Tools.
CLT_LD := /Library/Developer/CommandLineTools/usr/bin/ld

CXX      := clang++
CXXFLAGS := -fuse-ld=$(CLT_LD) -std=c++2c -O3

all: answer

answer: answer.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f answer

.PHONY: all clean
