CC = gcc
CFLAGS = -Wall -Wextra -g -O0 -MMD -MP
CPPFLAGS += -I.         

# Executable targets
TARGET = mini-slurm
TEST_TARGET = test_scheduler

# Shared source files
COMMON_SRCS = scheduler.c logger.c
COMMON_OBJS = $(COMMON_SRCS:.c=.o)

# Production application
SRCS = main.c $(COMMON_SRCS)
OBJS = $(SRCS:.c=.o)

# Unit test application
TEST_SRCS = tests/test_scheduler.c
TEST_OBJS = $(TEST_SRCS:.c=.o) $(COMMON_OBJS)

# Automatic header dependencies
DEPS = $(sort $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)). 

# Default target
all: $(TARGET)

# Link production executable
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Link unit test executable
$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Compile source files
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Build and execute unit tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Include generated dependencies
-include $(DEPS)

# Remove generated artifacts
clean:
	rm -f $(OBJS) $(TEST_OBJS) $(DEPS) $(TARGET) $(TEST_TARGET)

.PHONY: all test clean

