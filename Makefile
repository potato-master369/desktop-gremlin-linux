# ZE NEW AND IMPROVED POSIX MAKE VER
# Generated from Makefile.in by ./configure
.POSIX:

CC         = gcc
CFLAGS     = -O2 -pipe
CPPFLAGS   = 
LDFLAGS    = 
STRIP      = strip

PREFIX     = /usr
DATADIR    = /usr/share/desktop-gremlin-linux
DESKTOPDIR = /usr/share/applications

STD_CFLAGS   = -std=c99 -DGLIB_VERSION_MIN_REQUIRED=GLIB_VERSION_2_56 -DGLIB_VERSION_MAX_ALLOWED=GLIB_VERSION_2_80
ALL_CPPFLAGS = -DHAVE_GTK4_LAYER_SHELL -I/usr/pkg/include/dbus-1.0 -I/usr/pkg/lib/dbus-1.0/include -I/usr/pkg/include/gtk4-layer-shell -I/usr/pkg/include/gtk-4.0 -I/usr/pkg/include/pango-1.0 -I/usr/pkg/include/fribidi -I/usr/pkg/include -I/usr/pkg/include/harfbuzz -I/usr/pkg/include/gdk-pixbuf-2.0 -I/usr/pkg/include/cairo -I/usr/pkg/include/freetype2 -I/usr/pkg/include/libpng16 -I/usr/X11R7/include -D_REENTRANT -I/usr/X11R7/include/pixman-1 -I/usr/pkg/include/graphene-1.0 -I/usr/pkg/lib/graphene-1.0/include -mfpmath=sse -msse -msse2 -pthread -I/usr/pkg/include/glib-2.0 -I/usr/pkg/lib/glib-2.0/include -I/usr/X11R7/include $(CPPFLAGS)
ALL_CFLAGS   = $(CFLAGS) $(STD_CFLAGS)
ALL_LDFLAGS  = -L/usr/X11R7/lib -Wl,-R/usr/X11R7/lib $(LDFLAGS)
LIBS         = -L/usr/pkg/lib -ldbus-1 -lgtk4-layer-shell -lgtk-4 -lpangocairo-1.0 -lpango-1.0 -lharfbuzz -lgdk_pixbuf-2.0 -lcairo-gobject -lcairo -lgraphene-1.0 -lgio-2.0 -lgobject-2.0 -Wl,-R/usr/pkg/lib -lglib-2.0 -lintl -lm -lX11 -lXext -lXrender

COMPILE = $(CC) $(ALL_CPPFLAGS) $(ALL_CFLAGS) -c
LINK    = $(CC) $(ALL_CFLAGS) $(ALL_LDFLAGS)

TARGETS = degrli degrli_options degrli_installer degrli_options_pstub
OBJ     = dynamic.o config.o sounds.o asset.o animation.o trace.o hotspot.o
OPTOBJ  = options.o meme.o config_opt.o trace.o pkg.o
INSTOBJ = installer.o installer_payload.o trace.o installer_new.o installer_banner.o

CONFDIR = $(HOME)/.config/desktop-gremlin-linux

all: $(TARGETS)

# Main application
degrli: $(OBJ)
	$(LINK) -o $@ $(OBJ) $(LIBS)
	$(STRIP) $@

dynamic.o: src/main.c src/defines.h
	$(COMPILE) src/main.c -o $@

trace.o: src/trace.c src/trace.h
	$(COMPILE) src/trace.c -o $@

hotspot.o: src/hotspot.c src/hotspot.h
	$(COMPILE) src/hotspot.c -o $@

config.o: src/config.c src/config.h src/defines.h
	$(COMPILE) src/config.c -o $@

sounds.o: src/sounds.c src/sounds.h src/defines.h
	$(COMPILE) src/sounds.c -o $@

asset.o: src/asset.c src/asset.h src/defines.h
	$(COMPILE) src/asset.c -o $@

animation.o: src/animation.c src/animation.h src/defines.h
	$(COMPILE) src/animation.c -o $@

# Options application
degrli_options: $(OPTOBJ)
	$(LINK) -o $@ $(OPTOBJ) $(LIBS)
	$(STRIP) $@

meme.o: src/options/meme.c src/options/meme.h src/defines.h
	$(COMPILE) src/options/meme.c -o $@

config_opt.o: src/options/config.c src/options/config.h src/defines.h
	$(COMPILE) src/options/config.c -o $@

pkg.o: src/options/pkg.c
	$(COMPILE) src/options/pkg.c -o $@

options.o: src/options/main.c src/defines.h
	$(COMPILE) src/options/main.c -o $@

# Installer
degrli_installer: $(INSTOBJ)
	$(LINK) -o $@ $(INSTOBJ) $(LIBS)
	$(STRIP) $@

installer.o: src/installer/main.c src/defines.h
	$(COMPILE) src/installer/main.c -o $@

installer_new.o: src/installer/new-framework.c src/defines.h
	$(COMPILE) src/installer/new-framework.c -o $@

installer_payload.o: src/installer/payload.c src/installer/payload.h src/defines.h
	$(COMPILE) src/installer/payload.c -o $@

installer_banner.o: src/installer/banner.c
	$(COMPILE) src/installer/banner.c -o $@

# Options pkexec stub
degrli_options_pstub: src/options_pstub/main.c src/defines.h
	$(CC) $(ALL_CPPFLAGS) $(ALL_CFLAGS) $(ALL_LDFLAGS) src/options_pstub/main.c -o $@
	$(STRIP) $@

clean:
	rm -f $(OBJ) $(OPTOBJ) $(INSTOBJ) $(TARGETS)

distclean: clean
	rm -f Makefile

install:
	mkdir -p $(DESTDIR)$(PREFIX)/bin $(DESTDIR)$(DATADIR)/Sounds
	mkdir -p $(DESTDIR)$(DATADIR)/SpriteSheet $(DESTDIR)$(DATADIR)/dlpm/recipes
	mkdir -p $(DESTDIR)$(DESKTOPDIR)
	for f in degrli degrli_options degrli_options_pstub; do \
		rm -f $(DESTDIR)$(PREFIX)/bin/$$f && \
		cp $$f $(DESTDIR)$(PREFIX)/bin/$$f && \
		chmod 755 $(DESTDIR)$(PREFIX)/bin/$$f || exit 1; \
	done
	cp -R tool/recipes/. $(DESTDIR)$(DATADIR)/dlpm/recipes
	test -f $(DESTDIR)$(DATADIR)/dlpm/world || touch $(DESTDIR)$(DATADIR)/dlpm/world
	chmod 644 $(DESTDIR)$(DATADIR)/dlpm/world
	cp -R ass/Sounds/* $(DESTDIR)$(DATADIR)/Sounds/
	cp -R ass/SpriteSheet/* $(DESTDIR)$(DATADIR)/SpriteSheet/
	cp ass/degrli.desktop ass/degrli_options.desktop $(DESTDIR)$(DESKTOPDIR)/
	chmod 644 $(DESTDIR)$(DESKTOPDIR)/degrli.desktop $(DESTDIR)$(DESKTOPDIR)/degrli_options.desktop
	cp ass/app.png $(DESTDIR)$(DATADIR)/app.png
	chmod 644 $(DESTDIR)$(DATADIR)/app.png
	cp tool/fixup.py $(DESTDIR)$(DATADIR)/fixup.py
	chmod 755 $(DESTDIR)$(DATADIR)/fixup.py
	$(MAKE) install-conf
	-update-desktop-database -q

install-conf:
	mkdir -p "$(CONFDIR)"
	test -f "$(CONFDIR)/config.txt" || { cp ass/config.txt "$(CONFDIR)/config.txt" && chmod 644 "$(CONFDIR)/config.txt"; }

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/degrli $(DESTDIR)$(PREFIX)/bin/degrli_options
	rm -f $(DESTDIR)$(PREFIX)/bin/degrli_options_pstub
	rm -f $(DESTDIR)$(DESKTOPDIR)/degrli.desktop $(DESTDIR)$(DESKTOPDIR)/degrli_options.desktop
	rm -rf $(DESTDIR)$(DATADIR)

make-meme:
	glib-compile-resources src/options/app.gresource.xml --target=src/options/meme.c --generate-source
	glib-compile-resources src/options/app.gresource.xml --target=src/options/meme.h --generate-header

make-banner:
	glib-compile-resources src/installer/app.gresource.xml --target=src/installer/banner.c --generate-source
	glib-compile-resources src/installer/app.gresource.xml --target=src/installer/banner.h --generate-header

# .PHONY all clean distclean install install-conf uninstall make-meme make-banner
