CC = clang
CXX = clang++
LLVM_CONFIG ?= llvm-config
PYTHON ?= python3

APP_DIR := ../task1
SOURCE_IR := $(APP_DIR)/IR/raytracing-opt.ll
BUILD := build

LLVM_CXXFLAGS = $(shell $(LLVM_CONFIG) --cxxflags)
LLVM_LIBS = $(shell $(LLVM_CONFIG) --ldflags --libs core interpreter --system-libs)
SDL_CFLAGS = $(shell pkg-config --cflags sdl2)
SDL_LIBS = $(shell pkg-config --libs sdl2)

all: $(BUILD)/raytracing-interpreter

$(BUILD):
	mkdir -p $@

regenerate: | $(BUILD)
	$(PYTHON) ir_to_cpp.py $(SOURCE_IR) > $(BUILD)/app_ir_gen.cpp
	mv $(BUILD)/app_ir_gen.cpp app_ir_gen.cpp

$(BUILD)/app_ir_gen.o: app_ir_gen.cpp | $(BUILD)
	$(CXX) $(LLVM_CXXFLAGS) -O2 -c $< -o $@

$(BUILD)/runner.o: runner.cpp $(APP_DIR)/sim.h | $(BUILD)
	$(CXX) $(LLVM_CXXFLAGS) -O2 -I$(APP_DIR) -c $< -o $@

$(BUILD)/sim.o: $(APP_DIR)/sim.c $(APP_DIR)/sim.h | $(BUILD)
	$(CC) $(SDL_CFLAGS) -O2 -c $< -o $@

$(BUILD)/raytracing-interpreter: $(BUILD)/app_ir_gen.o $(BUILD)/runner.o $(BUILD)/sim.o
	$(CXX) $^ $(LLVM_LIBS) $(SDL_LIBS) -o $@

ir: $(BUILD)/raytracing-interpreter
	@./$< --emit-ir

run: $(BUILD)/raytracing-interpreter
	./$<

.PHONY: all regenerate ir run
