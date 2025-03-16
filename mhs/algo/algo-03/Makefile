CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -I..
GTEST_DIR = ../googletest
GTEST_INC = -I$(GTEST_DIR)/googletest/include
GTEST_LIB = $(GTEST_DIR)/build/lib/libgtest.a $(GTEST_DIR)/build/lib/libgtest_main.a
LDFLAGS = -pthread

# Find all test.cpp files
TEST_SOURCES := $(shell find . -name "test.cpp" -type f)

# Define test targets: each becomes <dir>/tests
TEST_TARGETS := $(TEST_SOURCES:test.cpp=tests)

.DELETE_ON_ERROR:

.PHONY: all clean setup-gtest test help

all: setup-gtest $(TEST_TARGETS)

# Setup GoogleTest if not already built
setup-gtest:
	@if [ ! -f "$(GTEST_LIB)" ]; then \
		echo "Building GoogleTest..."; \
		mkdir -p $(GTEST_DIR)/build && \
		cd $(GTEST_DIR)/build && \
		cmake .. -DCMAKE_CXX_FLAGS="-std=c++17" && \
		make -j$$(sysctl -n hw.logicalcpu 2>/dev/null || echo 4); \
	fi

# Template to build each test
define make_test_target
$(dir $(1))tests: $(1)test.cpp $(GTEST_LIB)
	@echo "Target: $$@, Dir: $$(dir $$@)"
	mkdir -p $$(dir $$@)
	@echo "Building $$@"
	$(CXX) $(CXXFLAGS) $$< $(GTEST_INC) -I. $(GTEST_LIB) $(LDFLAGS) -o $$@

.PHONY: $(notdir $(patsubst %/,%,$(dir $(1))))
$(notdir $(patsubst %/,%,$(dir $(1)))): $(dir $(1))tests
	@echo "=== Running tests in $(1) ==="
	@./$$<

endef

# Apply the template
$(foreach src,$(TEST_SOURCES),$(eval $(call make_test_target,$(dir $(src)))))

# Run all tests
test: all
	@echo "Running all tests..."
	@for target in $(TEST_TARGETS); do \
		echo "=== Running $$target ==="; \
		./$$target || exit 1; \
	done

# Clean build artifacts
clean:
	rm -f $(TEST_TARGETS)
	rm -rf $(GTEST_DIR)/build

# Show help
help:
	@echo "Available targets:"
	@echo "  all           - Build all test executables"
	@echo "  test          - Build and run all tests"
	@echo "  clean         - Remove build artifacts"
	@echo "  help          - Show this help"
	@echo ""
	@echo "Test sources:"
	@for src in $(TEST_SOURCES); do \
		echo "  $$src"; \
	done
	@echo ""
	@echo "Test targets:"
	@for tgt in $(TEST_TARGETS); do \
		echo "  $$tgt"; \
	done
	@echo ""
	@echo "Per-directory run targets:"
	@for src in $(TEST_SOURCES); do \
		dir=$$(dirname $$src); \
		name=$$(basename $$dir); \
		echo "  run-$$name   - Run tests in $$dir"; \
	done

# Debug target list
debug:
	@echo "DEBUG: TEST_SOURCES = $(TEST_SOURCES)"
	@echo "DEBUG: TEST_TARGETS = $(TEST_TARGETS)"

