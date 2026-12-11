BUILD_DIR ?= build
JOBS 	  ?= 8
ARGS	  ?=

.PHONY: config build clean test

config:
	cmake -B $(BUILD_DIR) -S .

build: config
	cmake --build $(BUILD_DIR) -j $(JOBS)

all_test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure -j $(JOBS)

run_test:
	cmake --build $(BUILD_DIR) --target $(T) -j $(JOBS)
	ctest --test-dir $(BUILD_DIR) --output-on-failure -L '^$(T)$$' -j $(JOBS)

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean build
