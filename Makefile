CXX ?= g++
SOURCES := $(wildcard src/*.cpp)
calendar: $(SOURCES) $(wildcard src/*.hpp)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++20 $(SOURCES) $(LDFLAGS)  -o $@
.PHONY: clean
clean:
	rm -f calendar

.PHONY: test
test: calendar
	python3 check.py
