CC = gcc
PREFIX ?= /usr/local
LUA_PKG ?= lua5.4
PKGS = sdl3 sdl3-image glib-2.0 gio-2.0 $(LUA_PKG) fontconfig

CFLAGS ?= -O2 -g
CPPFLAGS_ALL = -std=c99 -D_DEFAULT_SOURCE -Ivendor $(shell pkg-config --cflags $(PKGS))
WARN = -Wall -Wextra -Wpedantic -Wshadow -Wno-overlength-strings

BUILD = build
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,$(BUILD)/%.o,$(SRC)) $(BUILD)/runtime_embed.o
RUNTIME = $(sort $(wildcard runtime/*.lua))

ifeq ($(OS),Windows_NT)
	EXE    = .exe
	LDLIBS += $(shell pkg-config --libs $(PKGS)) -lm
else
	EXE    =
	LDLIBS += $(shell pkg-config --libs $(PKGS)) -lm -lpthread -ldl
endif

all: orpheus$(EXE)

orpheus$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD):
	mkdir -p $@

$(BUILD)/vendor_impl.o: src/vendor_impl.c | $(BUILD)
	$(CC) $(CPPFLAGS_ALL) $(CFLAGS) -w -c -o $@ $<

$(BUILD)/%.o: src/%.c $(wildcard src/*.h) | $(BUILD)
	$(CC) $(CPPFLAGS_ALL) $(CFLAGS) $(WARN) -c -o $@ $<

$(BUILD)/embed: tools/embed.c | $(BUILD)
	$(CC) -std=c99 -O1 -o $@ $<

$(BUILD)/runtime_embed.c: $(BUILD)/embed $(RUNTIME)
	$(BUILD)/embed $@ $(RUNTIME)

$(BUILD)/runtime_embed.o: $(BUILD)/runtime_embed.c
	$(CC) -std=c99 -c -o $@ $<

TESTDIR = $(CURDIR)/$(BUILD)/test
TESTEMV = SDL_VIDEO_DRIVER=offscreen XDG_CONFIG_HOME=$(TESTDIR)/config \
          XDG_DATA_HOME=$(TESTDIR)/data XDG_CACHE_HOME=$(TESTDIR)/cache

check: orpheus
	luac5.4 -p $(RUNTIME) examples/*.lua tests/*.lua
	rm -rf $(BUILD)/test
	$(TESTENV) ./orpheus --config tests/run.lua

run: orpheus
	$(DEVENV) ./orpheus $(ARGS)

install: orpheus
	install -Dm755 orpheus $(DESTDIR)$(PREFIX)/bin/orpheus
	install -d $(DESTDIR)$(PREFIX)/share/doc/orpheus/examples
	install -m644 README.md ARCHITECTURE.md $(DESTDIR)$(PREFIX)/share/doc/orpheus/
	install -m644 examples/*.lua $(DESTDIR)$(PREFIX)/share/doc/orpheus/examples/

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/orpheus
	rm -rf $(DESTDIR)$(PREFIX)/share/doc/orpheus

clean:
	rm -rf $(BUILD) orpheus$(EXE)

.PHONY: all run check install uninstall clean
