CXX = g++
CXXFLAGS = -Wall -Werror -Wextra -pedantic -std=c++20 -g -fprofile-arcs -ftest-coverage
CHECKFLAGS = -lgtest -lgtest_main -pthread

INCDIR = include
SRCDIR = source
TESTDIR = test
BUILDDIR = build
REPORTDIR = report

HEADERS = $(INCDIR)/s21_matrix_oop.h
SRC = $(wildcard $(SRCDIR)/*.cpp)
OBJ = $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(SRC))
TEST_SRC = $(TESTDIR)/s21_matrix_oop_test.cpp
TEST_OBJ = $(BUILDDIR)/test.o
LIB = $(BUILDDIR)/s21_matrix_oop.a
TARGET = $(BUILDDIR)/matrix_test

.PHONY: all clean rebuild test gcov_report format cppcheck wvalg

all: $(LIB) gcov_report format cppcheck wvalg

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp $(HEADERS)
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c $< -o $@

$(LIB): $(OBJ)
	ar rcs $@ $^

test: $(LIB) $(TEST_SRC)
	@echo "================ Running tests... ================"
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c $(TEST_SRC) -o $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ) $(TEST_OBJ) $(CHECKFLAGS) -lgcov
	@./$(TARGET)
	@echo "================================================"

#gcov_report: test
#	@echo "================ Running gcov_report... ================"
#	mkdir -p $(REPORTDIR)
#	lcov -o s21_matrix_oop.info -c -d $(BUILDDIR) \
		--exclude "/usr/*" \
		--exclude "*/test/*"
#	genhtml -o $(REPORTDIR) s21_matrix_oop.info 2>&1 | grep -E "Overall coverage rate:|lines......:|functions..:"
#	xdg-open ./$(REPORTDIR)/index.html > /dev/null 2>&1 || true
#	@echo "================================================"

gcov_report: test
	@echo "================ Generating coverage report ================"
	@mkdir -p report
	@gcovr --root . \
		--filter "include/" \
		--filter "source/" \
		--exclude ".*test.*" \
		--exclude ".*helper.*" \
		--html --html-details \
		--output report/coverage.html \
		--print-summary
	@xdg-open report/coverage.html 2>/dev/null || \
		open report/coverage.html 2>/dev/null || \
		start report/coverage.html 2>/dev/null || \
		echo "Please open report/coverage.html manually"
	@echo "============================================================"

format:
	@echo "================ Running clang-format... ================"
	@clang-format -style="{BasedOnStyle: Google}" -n $(SRCDIR)/*.cpp $(INCDIR)/*.h $(TESTDIR)/*.cpp > clang_format_output.txt 2>&1 || true
	@if [ -s clang_format_output.txt ]; then \
		echo "Clang-format made changes"; \
	else \
		echo "Clang-format is OK"; \
	fi
	@rm -f clang_format_output.txt
	@clang-format -style="{BasedOnStyle: Google}" -i $(SRCDIR)/*.cpp $(INCDIR)/*.h $(TESTDIR)/*.cpp
	@echo "================================================"

cppcheck:
	@echo ""================ Running cppcheck... "================" 
	@cppcheck \
		--enable=all \
		--language=c++ \
		-I $(INCDIR) \
		--suppress=missingIncludeSystem \
		--suppress=unmatchedSuppression \
		--suppress=checkersReport \
		--suppress=knownConditionTrueFalse \
		$(SRCDIR) $(TESTDIR) $(INCDIR)
	@echo "================================================"

wvalg: $(TARGET)
	@echo "================ VALGRIND CHECK ================"
	valgrind --tool=memcheck --leak-check=full \
		--track-origins=yes \
		--show-leak-kinds=all \
		--errors-for-leak-kinds=all \
		./$(TARGET) || (echo "Valgrind found errors"; exit 0)
	@echo "================================================"

clean:
	@rm -rf $(BUILDDIR) $(REPORTDIR) *.info *.txt *.gcda *.gcno *.gcov clang_format_output.txt

rebuild: clean all
