CXX = g++
CXXFLAGS = -Wall -Werror -Wextra -pedantic -std=c++20 -g --coverage
LDFLAGS = -lgtest -lgtest_main -pthread --coverage -L/usr/local/lib

CONTAINER_DIRS = containers containersplus
BUILDDIR = build
REPORTDIR = report
TARGET = $(BUILDDIR)/test_exec

TESTS = $(foreach dir,$(CONTAINER_DIRS),$(wildcard $(dir)/tests/*.cpp))
TEST_OBJ = $(patsubst %.cpp,$(BUILDDIR)/%.o,$(notdir $(TESTS)))

OS := $(shell uname -s)
ifeq ($(OS),Darwin)
	MEMCHECK_CMD = leaks -atExit --
	OPEN_CMD = open
else
	MEMCHECK_CMD = valgrind --tool=memcheck --leak-check=full \
	               --track-origins=yes --show-leak-kinds=all \
	               --errors-for-leak-kinds=all
	OPEN_CMD = xdg-open
endif

.PHONY: all clean test gcov_report format cppcheck wvalg rebuild

all: format test gcov_report cppcheck wvalg

$(BUILDDIR)/%.o: containers/tests/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -Icontainers/includes -Icontainersplus/includes -c $< -o $@

$(BUILDDIR)/%.o: containersplus/tests/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -Icontainers/includes -Icontainersplus/includes -c $< -o $@

test: $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(TEST_OBJ) $(LDFLAGS)
	@./$(TARGET)

gcov_report: test
	@echo "Generating coverage report..."
	@rm -f coverage.info coverage_filtered.info
	@rm -rf $(REPORTDIR)
	@mkdir -p $(REPORTDIR)
	@ROOT_DIR=$$(pwd); \
	echo "Step 1: Capturing coverage data..."; \
	lcov --capture --directory . --output-file coverage.info \
		--exclude '/usr/*' \
		--exclude '*/tests/*' \
		--exclude '*gtest*' \
		--exclude '*/ext/*' \
		--exclude '*/includes/*' \
		--ignore-errors unused; \
	if [ ! -f coverage.info ] || [ ! -s coverage.info ]; then \
		echo "Error: Failed to generate coverage.info or file is empty"; \
		exit 1; \
	fi; \
	echo "Step 2: Filtering coverage data..."; \
	lcov --remove coverage.info '*/.cache/*' -o coverage_filtered.info --ignore-errors unused; \
	if [ -f coverage_filtered.info ] && [ -s coverage_filtered.info ]; then \
		mv coverage_filtered.info coverage.info; \
	else \
		echo "Warning: Filtered file is empty, using original coverage.info"; \
	fi; \
	echo "Step 3: Generating HTML report..."; \
	genhtml coverage.info --output-directory $(REPORTDIR) --prefix=$$ROOT_DIR --ignore-errors unused --demangle-cpp; \
	if [ $$? -eq 0 ] && [ -d $(REPORTDIR) ] && [ -f $(REPORTDIR)/index.html ]; then \
		echo "Coverage report generated successfully!"; \
		echo "Report location: $(REPORTDIR)/index.html"; \
		echo "Coverage summary:"; \
		lcov --summary coverage.info; \
		($(OPEN_CMD) $(REPORTDIR)/index.html > /dev/null 2>&1 || echo "Could not open browser automatically. Open manually: file://$$ROOT_DIR/$(REPORTDIR)/index.html"); \
	else \
		echo "Error: Failed to generate HTML report"; \
		echo "Trying alternative command..."; \
		genhtml coverage.info --output-directory $(REPORTDIR) --prefix=$$ROOT_DIR --demangle-cpp; \
		if [ $$? -eq 0 ] && [ -f $(REPORTDIR)/index.html ]; then \
			echo "Alternative command succeeded!"; \
			($(OPEN_CMD) $(REPORTDIR)/index.html > /dev/null 2>&1 || echo "Could not open browser automatically. Open manually: file://$$ROOT_DIR/$(REPORTDIR)/index.html"); \
		else \
			echo "Please check if genhtml is installed correctly"; \
			exit 1; \
		fi; \
	fi

format:
	@echo "Running clang-format..."
	@clang-format -style="{BasedOnStyle: Google}" -n \
		$(foreach dir,$(CONTAINER_DIRS), \
			s21_containers.h s21_containersplus.h \
			$(wildcard $(dir)/templates/*.*pp) \
			$(wildcard $(dir)/includes/*.h) \
			$(wildcard $(dir)/includes/*.hpp) \
			$(wildcard $(dir)/tests/*.cpp)) > clang_format_output.txt 2>&1 || true
	@if [ -s clang_format_output.txt ]; then \
		echo "Clang-format made changes"; \
	else \
		echo "Clang-format is OK"; \
	fi
	@rm -f clang_format_output.txt
	@clang-format -style="{BasedOnStyle: Google}" -i \
		$(foreach dir,$(CONTAINER_DIRS), \
			s21_containers.h s21_containersplus.h \
			$(wildcard $(dir)/templates/*.*pp) \
			$(wildcard $(dir)/includes/*.h) \
			$(wildcard $(dir)/includes/*.hpp) \
			$(wildcard $(dir)/tests/*.cpp))

cppcheck:
	@echo "Running cppcheck..."
	@find containers containersplus \
		-type f \( -name '*.cpp' -o -name '*.hpp' -o -name '*.h' \) | \
		grep -v '/tests/' | \
		xargs cppcheck \
			--enable=all \
			--language=c++ \
			-I containers/includes -I containersplus/includes \
			--suppress=missingIncludeSystem \
			--suppress=unmatchedSuppression \
			--suppress=noExplicitConstructor \
			--suppress=useStlAlgorithm \
			--suppress=constParameter \
			--suppress=unusedFunction \
			|| true

wvalg: $(TARGET)
	@echo "Running memory checker (full report)..."
	@$(MEMCHECK_CMD) --num-callers=20 ./$(TARGET)

clean:
	rm -rf $(BUILDDIR) $(REPORTDIR) *.info *.txt

rebuild: clean all