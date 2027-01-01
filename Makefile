GREEN := \033[0;32m
RESET := \033[0m

CC = gcc
PREFIX ?= $(HOME)/.local
LUA_PKG ?= lua5.4
LUAC ?= $(shell command -v luac5.4 || command -v luac)

STATIC_PKGS  = sdl3-image sdl3 $(LUA_PKG)
DYNAMIC_PKGS = glib-2.0 gio-2.0 fontconfig
PKGS         = $(STATIC_PKGS) $(DYNAMIC_PKGS)

CFLAGS ?= -O2
CPPFLAGS_ALL = -std=c99 -D_DEFAULT_SOURCE -Ivendor $(shell pkg-config --cflags $(PKGS))
WARN = -Wall -Wextra -Wpedantic -Wshadow -Wno-overlength-strings

BUILD = build
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,$(BUILD)/%.o,$(SRC)) $(BUILD)/runtime_embed.o
RUNTIME = $(sort $(wildcard runtime/*.lua))

ifeq ($(OS),Windows_NT)
	EXE    = .exe
	LDLIBS += $(shell pkg-config --libs $(PKGS)) -lm
else ifeq ($(shell uname -s), Linux)
	EXE    =
	STATIC_LIBS = $(filter-out -lm -lpthread -pthread,$(shell pkg-config --libs $(STATIC_PKGS)))
	LDLIBS += -Wl,-Bstatic $(STATIC_LIBS) \
	          -Wl,-Bdynamic $(shell pkg-config --libs $(DYNAMIC_PKGS)) \
	          -lm -lpthread -ldl
else
	$(error Unsupported platform)
endif

BIN = orpheus$(EXE)
all: $(BIN)

$(BIN): $(OBJ)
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
TESTENV = SDL_VIDEO_DRIVER=offscreen XDG_CONFIG_HOME=$(TESTDIR)/config \
          XDG_DATA_HOME=$(TESTDIR)/data XDG_CACHE_HOME=$(TESTDIR)/cache

check: $(BIN)
	$(LUAC) -p $(RUNTIME) examples/*.lua tests/*.lua
	rm -rf $(BUILD)/test
	$(TESTENV) ./$(BIN) --config tests/run.lua

run: $(BIN)
	$(DEVENV) ./$(BIN) $(ARGS)

ifeq ($(OS),Windows_NT)

APPDIR ?= $(shell cygpath -u "$(LOCALAPPDATA)")/Programs/orpheus

install: $(BIN)
	mkdir -p "$(APPDIR)/bin" "$(APPDIR)/etc"
	cp $(BIN) "$(APPDIR)/bin/"
	ldd $(BIN) | awk -v p="$(MINGW_PREFIX)/" 'index($$3, p) == 1 {print $$3}' | xargs -I{} cp {} "$(APPDIR)/bin/"
	@for f in libjpeg-*.dll libpng*.dll libwebp*.dll libwebpdemux-*.dll libtiff-*.dll libavif-*.dll libjxl*.dll; do \
		[ -f "$(MINGW_PREFIX)/bin/$$f" ] && cp "$(MINGW_PREFIX)/bin/$$f" "$(APPDIR)/bin/" || true; \
	done
	@ldd "$(APPDIR)/bin/"*.dll | awk -v p="$(MINGW_PREFIX)/" 'index($$3, p) == 1 {print $$3}' | sort -u | xargs -I{} cp -u {} "$(APPDIR)/bin/"
	cp $(MINGW_PREFIX)/bin/gspawn-win64-helper*.exe "$(APPDIR)/bin/"
	cp -rL $(MINGW_PREFIX)/etc/fonts "$(APPDIR)/etc/"
	cp LICENSE "$(APPDIR)/"
	cp -r examples "$(APPDIR)/"
	mdbook build docs
	cp -r docs/book "$(APPDIR)/"

	@printf "\n$(GREEN)orpheus binary installed in $(APPDIR)/bin/$(BIN)$(RESET)\n"
	@printf "$(GREEN)orpheus documentation installed in $(APPDIR)/book$(RESET)\n"

uninstall:
	rm -rf "$(APPDIR)"

else

install: $(BIN)
	install -Dm755 orpheus $(DESTDIR)$(PREFIX)/bin/$(BIN)
	install -d $(DESTDIR)$(PREFIX)/share/doc/orpheus/examples
	install -m644 LICENSE $(DESTDIR)$(PREFIX)/share/doc/orpheus/
	install -m644 examples/*.lua $(DESTDIR)$(PREFIX)/share/doc/orpheus/examples/
	mdbook build docs
	install -d $(DESTDIR)$(PREFIX)/share/doc/orpheus/book
	cp -a docs/book/. $(DESTDIR)$(PREFIX)/share/doc/orpheus/book/

	@printf "\n$(GREEN)orpheus binary installed in $(DESTDIR)$(PREFIX)/bin/$(BIN)$(RESET)\n"
	@printf "$(GREEN)orpheus documentation installed in $(DESTDIR)$(PREFIX)/share/doc/orpheus/$(RESET)\n"

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/$(BIN)
	rm -rf $(DESTDIR)$(PREFIX)/share/doc/orpheus

endif

clean:
	rm -rf $(BUILD) $(BIN)

.PHONY: all run check install uninstall clean
