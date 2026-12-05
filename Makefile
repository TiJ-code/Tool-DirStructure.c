BUILD_DIR := cmake-build

.PHONY: all build static clean configure

all: build

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release

build: configure
	cmake --build $(BUILD_DIR) --target structure
	cp $(BUILD_DIR)/structure $@

static: configure
	cmake --build $(BUILD_DIR) --target structure-static
	cp $(BUILD_DIR)/structure-static build-static

clean:
	rm -rf $(BUILD_DIR) build build-static
