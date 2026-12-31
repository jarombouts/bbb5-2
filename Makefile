CXX ?= c++
CXXFLAGS ?= -O3 -std=c++17 -Wall -Wextra -pedantic
LDLIBS = -lgmpxx -lgmp
TOOLS = BBB5-check lower generate certify independent54 exact_clock weighted_clock direct_mod

.PHONY: all check full clean
all: $(TOOLS)

$(TOOLS): %: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

check: lower
	python3 record_clock.py
	python3 checks.py
	./lower word.2bit

full: check all
	./BBB5-check
	python3 unpack.py
	./generate generated.bin
	cmp residues.bin generated.bin
	./independent54
	./certify residues.bin computed.txt
	cmp steps.txt computed.txt
	./direct_mod residues.bin steps.txt
	./exact_clock direct.txt
	cmp steps.txt direct.txt
	./weighted_clock residues.bin clock-be.bin weighted.txt
	cmp steps.txt weighted.txt
	python3 checks.py --negative
	@echo "Full replication passed."

clean:
	rm -f $(TOOLS) clock-be.bin generated.bin residues.bin computed.txt direct.txt weighted.txt
