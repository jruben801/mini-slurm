.DEFAULT_GOAL := all

BUILD ?= debug
CC = gcc

CFLAGS = -Wall -Wextra -MMD -MP
CPPFLAGS += -I.

ifeq ($(BUILD),debug)
	CFLAGS += -g -O0
else ifeq ($(BUILD),release)
	CFLAGS += -g -O2
else
    $(error Unsupported build configuration: $(BUILD))
endif

BUILD_DIR := build/$(BUILD)

# Executable targets
TARGET := $(BUILD_DIR)/mini-slurm
TEST_TARGET := $(BUILD_DIR)/test_scheduler

# Shared source files
COMMON_SRCS := scheduler.c logger.c
COMMON_OBJS := $(COMMON_SRCS:%.c=$(BUILD_DIR)/%.o)

# Production application
SRCS := main.c $(COMMON_SRCS)
OBJS := $(SRCS:%.c=$(BUILD_DIR)/%.o)

# Unit test application
TEST_SRCS = tests/test_scheduler.c
TEST_OBJS := $(TEST_SRCS:%.c=$(BUILD_DIR)/%.o) $(COMMON_OBJS)

# Automatic header dependencies
DEPS = $(sort $(OBJS:.o=.d) $(TEST_OBJS:.o=.d))

# Default target
all: $(TARGET)

# Link production executable
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Link unit test executable
$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Compile source files
$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Build and execute unit tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Include generated dependencies
-include $(DEPS)

# Remove generated artifacts
clean:
	rm -rf build/

.PHONY: all clean test print-config

print-config:
	@echo "BUILD       = $(BUILD)"
	@echo "BUILD_DIR   = $(BUILD_DIR)"
	@echo "CFLAGS      = $(CFLAGS)"
	@echo "CPPFLAGS    = $(CPPFLAGS)"
	@echo "TARGET      = $(TARGET)"
	@echo "TEST_TARGET = $(TEST_TARGET)"
	@echo "COMMON_OBJS = $(COMMON_OBJS)"
	@echo "OBJS        = $(OBJS)"
	@echo "TEST_OBJS   = $(TEST_OBJS)"
	@echo "DEPS        = $(DEPS)"