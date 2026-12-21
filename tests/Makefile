CXX      ?= g++
CXXFLAGS ?= -std=c++20 -Wall -MMD -MP -O2 -I../inc/

CLANG_FORMAT ?= clang-format
FORMAT_STYLE := ../.clang-format

BIN_DIR := bin
SRCS    := $(wildcard *.test.cpp)
BINS    := $(patsubst %.test.cpp,$(BIN_DIR)/%,$(SRCS))

DEPENDENCIES := $(BINS:=.d)

HEADERS := testsuite.hpp

.PHONY: all test format clean

-include $(DEPENDENCIES)

all: $(BINS)

$(BIN_DIR)/%: %.test.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR):
	mkdir -p $@

test: $(BINS)
	@for t in $(BINS); do \
		echo "==> $$t"; \
		$$t || exit 1; \
	done

format:
	$(CLANG_FORMAT) -i -style=file:$(FORMAT_STYLE) $(SRCS) $(HEADERS)

clean:
	rm -rf $(BIN_DIR)