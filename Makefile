CXX := g++
CC := gcc

CXXFLAGS := -std=c++17 -Wall -Wextra
CFLAGS := -Wall -Wextra
CPPFLAGS := -Iheader -Isrc-modules

MODULE_SOURCES := $(wildcard src-modules/*.c)
MODULE_TARGETS := $(patsubst src-modules/%.c,modules/%,$(MODULE_SOURCES))
MODULE_TARGETS := $(patsubst modules/image_view,modules/image-view,$(MODULE_TARGETS))

.PHONY: all clean

all: dxcZ-main $(MODULE_TARGETS)

dxcZ-main: dxcZ-main.cpp header/defines.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

modules:
	mkdir -p modules

modules/%: src-modules/%.c | modules
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@

modules/image-view: src-modules/image_view.c src-modules/stb_image.h | modules
	$(CC) $(CPPFLAGS) $(CFLAGS) \
		$$(pkg-config --cflags sdl2) $< \
		-o $@ $$(pkg-config --libs sdl2) -lm

clean:
	rm -f dxcZ-main $(MODULE_TARGETS)

