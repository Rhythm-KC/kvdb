BUILD_DIR ?= build
JOBS 	  ?= 8
ARGS	  ?=
FILTERS   ?=


.PHONY: config build clean test

config:
	cmake -B $(BUILD_DIR) -S .

build: config
	cmake --build $(BUILD_DIR) -j $(JOBS)

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure -j $(JOBS) \
	    $(if $(FILTERS), -R $(FILTERS)) $(ARGS)

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean build
