.PHONY: build compile clean

build:
	cmake -B build -S .

compile: build
	cd build/ && make

clean:
	rm -rf build
