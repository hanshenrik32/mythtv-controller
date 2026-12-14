C = cc
CC = g++
# CFLAGS for 32bits -m32 / 64 bits -m64
# -Wall
CFLAGS =  -Wno-format-truncation -pthread -m64 -std=c++17 -Wno-format-overflow Wformat-truncation -Wformat-truncation=2 -Wregister
LDFLAGS= 

PROG       = mythtv-controller
EXECUTABLE = mythtv-controller
CONFIG_FILE= mythtv-controller.conf
DESTDIR    = /opt/mythtv-controller
DESTDIRBIN = /usr/bin
DESTIMG    = /opt/mythtv-controller/images
DESTLIBDIR = /usr/local/lib
DESTHDRDIR = /usr/local/include/fmodex
ETCDIR     = /etc
FMODFILE   = fmodstudioapi20400linux
BINPROG    = /usr/bin/mythtv-controller
FREETYPELIB= /usr/lib/x86_64-linux-gnu/libfreetype.so
LBITS := $(shell getconf LONG_BIT)

BUILD_NUMBER_FILE=build-number.txt

# check 64 bits ver
# download from http://www.fmod.org/download/#StudioAPIDownloads

LIRCSOURCES := $(shell find /usr/lib/ -name 'liblirc_client.so')

LIBICAL := $(shell find /usr/lib/ -name 'libical.so')

GTK := $(shell pkg-config --cflags --libs gtk+-3.0)

ifeq ($(LBITS),64)
	LIBFMT := $(shell find /usr/lib/x86_64-linux-gnu/ -name 'libfmt.so')
else 
	LIBFMT := $(shell find /usr/lib/i386-linux-gnu/ -name 'libfmt.so')
endif


ifeq ($(LBITS),64)
	LIBFMOD    = $(shell find /opt/mythtv-controller/fmodstudioapi20400linux/api/core/lib/x86_64/ -name 'libfmod.so')
	CFLAGS = -pthread -m64
	FREETYPELIB = /usr/lib/x86_64-linux-gnu/libfreetype.so
else
	LIBFMOD    = $(shell find /opt/mythtv-controller/fmodstudioapi20400linux/api/core/lib/x86/ -name 'libfmod.so')
    CFLAGS = -pthread -m32
	FREETYPELIB = /usr/lib/i386-linux-gnu/libfreetype.so
endif


ifeq ($(LBITS),64)
	STDCLIB = /usr/lib/x86_64-linux-gnu/libstdc++.so.6
	LIBGL:=$(shell find /usr/lib/ -name 'libGL.so')
	LIBGLC:=$(shell find /usr/lib/ -name 'libGLC.so')
else
	STDCLIB = /usr/lib/i386-linux-gnu/libstdc++.so.6
	LIBGL:=$(shell find /usr/lib/ -name 'libGL.so')
	LIBGLC:=$(shell find /usr/lib/ -name 'libGLC.so')
endif

CPPFLAGS += $(shell pkg-config --cflags icu-uc icu-i18n)
LDLIBS   += $(shell pkg-config --libs icu-uc icu-i18n)

OPTS = -I"/usr/include/mysql" -I/usr/include/libxml2 -I"/usr/local/lib/" -I"/usr/lib" -I"/usr/include/lirc" -I/usr/include/freetype2 -I/usr/include/libpng16 $(LIBGLC) $(LIBFMOD) $(LIBICAL) $(LIBFMT) $(LIRCSOURCES) $(GTK)

SRCS = main.cpp renderer.cpp shader.cpp utility.cpp readjpg.cpp myctrl_readwebfile.cpp myth_ttffont.cpp myctrl_stream.cpp myctrl_radio.cpp myth_setupsql.cpp myctrl_tidal2.cpp myctrl_mplaylist.cpp myctrl_music.cpp myctrl_movie.cpp myctrl_torrent.cpp myctrl_spotify.cpp myctrl_recorded.cpp myctrl_tvprg.cpp myth_vlcplayer.cpp myth_saver.cpp checknet.cpp myth_setup.cpp mongoose-master/mongoose.c json-parser/json.c

ifeq ($(shell uname),Darwin)
	LIBS = -framework OpenGL -framework GLUT
else
	LIBS =  -lGLEW -lGL -lglut -lGLU -lSDL -lIL -lSDL_image -lpthread -lxml2 `sdl-config --libs` -lSDL_image -lfmt -lmysqlclient -lcurl -lfreetype -ljsoncpp -lm -lmediainfo -lfmt -ltorrent-rasterbar -lvlc -ljsoncpp -lX11 -lgtk-3 -lgdk-3 -licui18n -licuuc -licudata
endif

all:
	@echo "mythtv-controller ver 0.50.x \nPossible targets:"
	@echo "'sudo sh apt-get.sh'        - Install software required by mythtv-controller"
	@echo "'sudo make installsound'    - Install FMOD/irrklang sound system"
	@echo "'make compile'              - Compile mythtv-controller"
	@echo "'sudo make install'         - Install mythtv-controller in /usr/share/mythtv-controller"
	@echo "'sudo make installtidal-dl' - Install tidal-dl"
	@echo "'sudo make uninstall'       - Uninstall mythtv-controller FMOD/irrKlang libraries and headers"



compile: $(PROG)
	@if [ ! -e build-number.txt ]; then touch build-number.txt; fi
	@if test -e build-number.txt; then echo $$(($$(cat build-number.txt) + 1)) > build-number.txt; fi
$(PROG): $(SRCS) $(BUILD_NUMBER_FILE)
	$(CC) $(CFLAGS) -march=native -O0 -ggdb -o $(PROG) $(SRCS) $(OPTS) $(LIBS) $(LDFLAGS)

#$(CC) $(CFLAGS) -ggdb -o $(PROG) $(SRCS) $(OPTS) $(LIBS)


Debug: $(PROG)

mysqlfix:
	echo 'sql_mode = "STRICT_TRANS_TABLES,NO_ZERO_IN_DATE,NO_ZERO_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_AUTO_CREATE_USER,NO_ENGINE_SUBSTITUTION"' > /etc/mysql/mysql.conf.d/mysqld.cnf
	service mysql restart        



uninstall:
	rm -f $(DESTDIR)
	rm -f $(BINPROG)

clean:
	@if test -e mythtv-controller; then rm mythtv-controller; fi

installsound:
	@echo "Install fmod sound system ver 4.44.41"
	#@if test -e /etc/mythtv-controller.conf; then echo "mythtv-controller config exist. No update"; else cp $(CONFIG_FILE) ${ETCDIR}; fi
	mkdir -p $(DESTDIR)
	cp -r $(FMODFILE) $(DESTDIR)
	cd $(DESTDIR)
	touch /etc/mythtv-controller.conf
	chmod 777 /etc/mythtv-controller.conf
	#remove old link
	if test -e /usr/lib/libfmod.so.12; then rm /usr/lib/libfmod.so.12; fi
	if test -e /usr/lib/libfmod.so.13; then rm /usr/lib/libfmod.so.13; fi
	if test -e /usr/lib/libfmod.so.14; then rm /usr/lib/libfmod.so.14; fi
	ln -s /opt/mythtv-controller/fmodstudioapi20400linux/api/core/lib/x86_64/libfmod.so /usr/lib/libfmod.so.15
	@echo "Done installing fmod32/64 bit version 4.44.41"
	@echo "Sound system installed."



installtidal-dl:
	/usr/bin/pip install tidal-dl
	@echo "you have to copy tidal-dl from you homedir to /usr/bin/

install:
	@echo "Installing mythtv-controller ver 0.50.x in /opt/mythtv-controller."
	@mkdir -p /opt/mythtv-controller/images/radiostations
	@mkdir -p /opt/mythtv-controller/images/tv_icons/program_icons/
	@mkdir -p /opt/mythtv-controller/convert/hires
	@mkdir -p /opt/mythtv-controller/images/mythnetvision
	@if test -e /etc/mythtv-controller.conf; then echo "mythtv-controller config exist. No update"; else cp $(CONFIG_FILE) ${ETCDIR}; fi
	@chmod 777 /etc/mythtv-controller.conf
	@cp -r -p images tema1 tema2 tema3 tema4 tema5 tema6 tema7 tema8 tema9 tema10 tema11 tema12 tema13 tema14 tema15  $(DESTDIR)
	#@cp -r xmltv_config $(DESTDIR)	
	@cp mythtv-controller $(DESTDIRBIN)
	@cp mythtv-controller.png  /opt/mythtv-controller/mythtv-controller.png
	@cp mythtv-controller.desktop /usr/share/applications/
	if test -e ~/.local/share/applications; then cp mythtv-controller.desktop  ~/.local/share/applications; fi
	@cp mythtv-controller.desktop ~/Desktop
	#@cp xmltv_config/*  ~/.xmltv/
	#@chmod 666 ~/.xmltv/*
	@chmod 777 /opt/mythtv-controller/tema*
	@if ! test -e ~/.lirc; then \
	  mkdir -p ~/.lirc/; \
	  mkdir ~/.lircrc; \
	  cp lirc/mythtv-controller* ~/.lirc/; fi
	# replace "-" with "_" for database username
	MAINDB="mythtvcontroller"
	./createdb.sh mythtvcontroller


