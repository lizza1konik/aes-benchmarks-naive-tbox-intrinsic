CXX = g++
CXXFLAGS =  -Ofast -march=armv8-a+crypto
LDFLAGS =


SOURCES = main.cpp
NAIVE_SRC = aes_naive.cpp
TBOX_SRC = aes_tbox.cpp
INTRINSIC_SRC = aes_intrinsic.cpp
TEST_SRC = test.cpp

NAIVE_EXE = aes_naive
TBOX_EXE = aes_tbox
INTRINSIC_EXE = aes_intrinsic
NAIVE_TEST = test_naive
TBOX_TEST = test_tbox
INTRINSIC_TEST = test_intrinsic

all: $(NAIVE_EXE) $(TBOX_EXE) $(INTRINSIC_EXE)

$(NAIVE_EXE): $(SOURCES) $(NAIVE_SRC)
	$(CXX) $(CXXFLAGS) -DVERSION_NAIVE -o $@ $(SOURCES) $(NAIVE_SRC) $(LDFLAGS)

$(TBOX_EXE): $(SOURCES) $(TBOX_SRC)
	$(CXX) $(CXXFLAGS) -DVERSION_TBOX -o $@ $(SOURCES) $(TBOX_SRC) $(LDFLAGS)

$(INTRINSIC_EXE): $(SOURCES) $(INTRINSIC_SRC)
	$(CXX) $(CXXFLAGS) -DVERSION_INTRINSIC -o $@ $(SOURCES) $(INTRINSIC_SRC) $(LDFLAGS)

tests: $(NAIVE_TEST) $(TBOX_TEST) $(INTRINSIC_TEST)

$(NAIVE_TEST): $(TEST_SRC) $(NAIVE_SRC)
	$(CXX) $(CXXFLAGS) -DVERSION_NAIVE -o $@ $(TEST_SRC) $(NAIVE_SRC) $(LDFLAGS)

$(TBOX_TEST): $(TEST_SRC) $(TBOX_SRC)
	$(CXX) $(CXXFLAGS) -DVERSION_TBOX -o $@ $(TEST_SRC) $(TBOX_SRC) $(LDFLAGS)

$(INTRINSIC_TEST): $(TEST_SRC) $(INTRINSIC_SRC)
	$(CXX) $(CXXFLAGS) -DVERSION_INTRINSIC -o $@ $(TEST_SRC) $(INTRINSIC_SRC) $(LDFLAGS)

run: tests all
	@echo "Running Naive Version Tests..."
	@./$(NAIVE_TEST)
	@echo "Running Naive Version..."
	@./$(NAIVE_EXE)

	@echo "Running T-Box Version Tests..."
	@./$(TBOX_TEST)
	@echo "Running T-Box Version..."
	@./$(TBOX_EXE)

	@echo "Running Intrinsic Version Tests..."
	@./$(INTRINSIC_TEST)
	@echo "Running Intrinsic Version..."
	@./$(INTRINSIC_EXE)


clean:
	rm -f $(NAIVE_EXE) $(TBOX_EXE) $(NAIVE_TEST) $(TBOX_TEST) $(INTRINSIC_TEST) $(INTRINSIC_EXE)
