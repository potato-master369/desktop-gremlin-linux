# Makefile for desktop-gremlin-linux
# Copyright (C) potato-master369 2026

CC          ?= cc
STRIP       ?= strip
PKG_CONFIG  ?= pkg-config

PREFIX      ?= /usr
DATADIR     ?= $(PREFIX)/share/desktop-gremlin-linux
DESKTOPDIR  ?= $(PREFIX)/share/applications

X11BASE     ?= /usr/X11R7

# Dependencies
GTK_CFLAGS := $(shell $(PKG_CONFIG) --cflags gtk4 gio-2.0 dbus-1)
GTK_LIBS   := $(shell $(PKG_CONFIG) --libs gtk4 gio-2.0 dbus-1)

# Optional GTK4 Layer Shell
WITH_LAYER_SHELL ?= auto

ifeq ($(WITH_LAYER_SHELL),auto)
WITH_LAYER_SHELL := $(shell $(PKG_CONFIG) --exists gtk4-layer-shell-0 && echo 1 || echo 0)
endif

ifeq ($(WITH_LAYER_SHELL),1)
LAYER_CFLAGS := $(shell $(PKG_CONFIG) --cflags gtk4-layer-shell-0)
LAYER_LIBS   := $(shell $(PKG_CONFIG) --libs gtk4-layer-shell-0)
CPPFLAGS     += -DHAVE_GTK4_LAYER_SHELL
else
LAYER_CFLAGS :=
LAYER_LIBS   :=
endif

CPPFLAGS += $(GTK_CFLAGS) $(LAYER_CFLAGS) -I$(X11BASE)/include

CFLAGS ?= -O2
CFLAGS += -std=c99 \
          -DGLIB_VERSION_MIN_REQUIRED=GLIB_VERSION_2_56 \
          -DGLIB_VERSION_MAX_ALLOWED=GLIB_VERSION_2_80

LDFLAGS += -L$(X11BASE)/lib -Wl,-R$(X11BASE)/lib

LDLIBS += $(GTK_LIBS) $(LAYER_LIBS) -lm -lX11 -lXext -lXrender

TARGETS = degrli degrli_options degrli_installer degrli_options_pstub

OBJ     = dynamic.o config.o sounds.o asset.o animation.o trace.o hotspot.o
OPTOBJ  = options.o meme.o config_opt.o trace.o pkg.o
INSTOBJ = installer.o installer_payload.o trace.o installer_new.o installer_banner.o

# Debug build
debug: CFLAGS = -g -O0 -std=c99 -DDEBUG
debug: clean $(TARGETS)

# Default target
all: $(TARGETS)

# Main application
degrli: $(OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)
	$(STRIP) $@

dynamic.o: src/main.c src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

trace.o: src/trace.c src/trace.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

hotspot.o: src/hotspot.c src/hotspot.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

config.o: src/config.c src/config.h src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

sounds.o: src/sounds.c src/sounds.h src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

asset.o: src/asset.c src/asset.h src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

animation.o: src/animation.c src/animation.h src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Options application
degrli_options: $(OPTOBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $(OPTOBJ) $(LDLIBS)
	$(STRIP) $@

meme.o: src/options/meme.c src/options/meme.h src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

config_opt.o: src/options/config.c src/options/config.h src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

pkg.o: src/options/pkg.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

options.o: src/options/main.c src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Installer
degrli_installer: $(INSTOBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $(INSTOBJ) $(LDLIBS)
	$(STRIP) $@

installer.o: src/installer/main.c src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

installer_new.o: src/installer/new-framework.c src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

installer_payload.o: src/installer/payload.c src/installer/payload.h src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

installer_banner.o: src/installer/banner.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Options pkexec stub
degrli_options_pstub: src/options_pstub/main.c src/defines.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -o $@
	$(STRIP) $@

# Clean
clean:
	rm -f $(OBJ) $(TARGETS) $(OPTOBJ) $(INSTOBJ)

# Install
install:
	install -d $(DESTDIR)$(PREFIX)/bin
	install -d $(DESTDIR)$(DATADIR)/Sounds
	install -d $(DESTDIR)$(DATADIR)/SpriteSheet
	install -d $(DESTDIR)$(DATADIR)/dlpm
	install -d $(DESTDIR)$(DATADIR)/dlpm/recipes
	install -d $(HOME)/.config/desktop-gremlin-linux
	install -m 755 degrli $(DESTDIR)$(PREFIX)/bin/degrli
	install -m 755 degrli_options $(DESTDIR)$(PREFIX)/bin/degrli_options
	install -m 755 degrli_options_pstub $(DESTDIR)$(PREFIX)/bin/degrli_options_pstub
	cp -r tool/recipes/. $(DESTDIR)$(DATADIR)/dlpm/recipes
	test -f $(DESTDIR)$(DATADIR)/dlpm/world || touch $(DESTDIR)$(DATADIR)/dlpm/world
	chmod 644 $(DESTDIR)$(DATADIR)/dlpm/world
	cp -r ass/Sounds/* $(DESTDIR)$(DATADIR)/Sounds/
	install -d $(DESTDIR)$(DESKTOPDIR)
	install -m 644 ass/degrli.desktop $(DESTDIR)$(DESKTOPDIR)/degrli.desktop
	install -m 644 ass/degrli_options.desktop $(DESTDIR)$(DESKTOPDIR)/degrli_options.desktop
	install -m 644 ass/app.png $(DESTDIR)$(DATADIR)/app.png
	install -m 755 tool/fixup.py $(DESTDIR)$(DATADIR)/fixup.py
	cp -r ass/SpriteSheet/* $(DESTDIR)$(DATADIR)/SpriteSheet
	test -f $(HOME)/.config/desktop-gremlin-linux/config.txt || \
		install -m 644 ass/config.txt $(HOME)/.config/desktop-gremlin-linux/config.txt
	-update-desktop-database -q

install-conf:
	install -d $(HOME)/.config/desktop-gremlin-linux
	test -f $(HOME)/.config/desktop-gremlin-linux/config.txt || \
		install -m 644 ass/config.txt $(HOME)/.config/desktop-gremlin-linux/config.txt

make-meme:
	glib-compile-resources src/options/app.gresource.xml --target=src/options/meme.c --generate-source
	glib-compile-resources src/options/app.gresource.xml --target=src/options/meme.h --generate-header

make-banner:
	glib-compile-resources src/installer/app.gresource.xml --target=src/installer/banner.c --generate-source
	glib-compile-resources src/installer/app.gresource.xml --target=src/installer/banner.h --generate-header

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/degrli
	rm -f $(DESTDIR)$(PREFIX)/bin/degrli_options
	rm -rf $(DESTDIR)$(DATADIR)

.PHONY: all debug clean install uninstall make-meme install-conf
