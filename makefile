CXX      := g++
PKGCFLAGS := $(shell pkg-config --cflags gtk+-3.0 webkit2gtk-4.1)
PKGLIBS   := $(shell pkg-config --libs gtk+-3.0 webkit2gtk-4.1)
CXXFLAGS := -std=c++17 -Wall $(PKGCFLAGS)
LDFLAGS  := $(PKGLIBS)

.PHONY: all clean install
all: youtube_search

youtube_search: youtube_search.cc webui/webui.o
	${CXX} -o youtube_search youtube_search.cc webui/webui.o ${CXXFLAGS} ${LDFLAGS}

clean:
	rm -rf youtube_search

install:
	mv youtube_search ~/.local/share/openutilsmcp/utils