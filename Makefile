.PHONY: build

build:
	mkdir -p build
	g++ -O2 --std=c++17 -Isrc -o build/entrypoint src/entrypoint/entrypoint.cpp
