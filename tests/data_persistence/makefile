# Makefile for Data Persistence Tests

CXX = g++
CFLAGS = -g -Wall -pthread
# Google Test/Mock headers
INCLUDES = -I/usr/include/gtest -I/usr/include/gmock -I../../trunk/nsv80_linux/RUNV3/ForOmron -I../../libs/FgwLinux/Source/lib/EvtMem

# Libraries
LIBS = -lgtest -lgtest_main -lgmock -lpthread

# Targets
TARGET = run_tests

# Source files
SRC_DIR_CONTROLLER = ../../trunk/nsv80_linux/RUNV3/ForOmron
SRC_DIR_BACKEND = ../../libs/FgwLinux/Source/lib/EvtMem

# Object files
OBJS = FramSyncController.o FramSyncController_test.o FramFileBackend_test.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CFLAGS) -o $@ $^ $(LIBS)

# Compile Controller
FramSyncController.o: $(SRC_DIR_CONTROLLER)/FramSyncController.cpp
	$(CXX) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile Backend
FramFileBackend.o: $(SRC_DIR_BACKEND)/FramFileBackend.c
	$(CXX) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile Tests
FramSyncController_test.o: FramSyncController_test.cpp
	$(CXX) $(CFLAGS) $(INCLUDES) -c $< -o $@

FramFileBackend_test.o: FramFileBackend_test.cpp $(SRC_DIR_BACKEND)/FramFileBackend.c
	$(CXX) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS) FramFileBackend.o *.gcda *.gcno *.gcov coverage.info
	rm -rf coverage_report

run: $(TARGET)
	./$(TARGET)

coverage: clean
	$(MAKE) CFLAGS="-g -Wall -pthread -fprofile-arcs -ftest-coverage -Wno-stringop-truncation" $(TARGET)
	./$(TARGET)
	gcov FramSyncController.gcda
	gcov FramFileBackend_test.gcda
	lcov --capture --directory . --output-file coverage.info
	lcov --remove coverage.info '/usr/*' '*/googletest/*' '*/tests/*' --output-file coverage.info
	genhtml coverage.info --output-directory coverage_report
