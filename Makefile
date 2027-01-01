# SPDX-License-Identifier: GPL-3.0-or-later
CFLAGS ?= -O2
CXXFLAGS ?= -O2
DESTDIR ?=
name := gadtools
so := build/$(name).so
includes := include/infiltratr
headers := $(wildcard $(includes)/*.h $(includes)/*.hpp $(includes)/$(name)/*.hpp)
sources := $(wildcard src/*.cpp)
flags := -fPIC -Wall -Wextra -Wpedantic -Werror -Iinclude -I$(includes)/$(name)
link := -Wl,--version-script=src/exports.map,-soname,$(name).so,-z,relro,-z,now,-z,defs

.PHONY: all install
all: $(so)

intuition_rev := 37833dbd2520995e2bc1941d1667168c4bc92450
intuition := build/intuition-$(intuition_rev)
intuition_so := $(intuition)/build/intuition.so

$(intuition)/.ready:
	@mkdir -p build
	git init --quiet "$(intuition)"
	git -C "$(intuition)" fetch --quiet --depth=1 https://github.com/Infiltrator-Projects/Intuition.git "$(intuition_rev)"
	git -C "$(intuition)" checkout --quiet --detach FETCH_HEAD
	@test "$$(git -C "$(intuition)" rev-parse HEAD)" = "$(intuition_rev)"
	@touch $@

$(intuition_so): $(intuition)/.ready
	$(MAKE) -C "$(intuition)" all

flags += -I$(intuition)/include
dependencies := $(intuition_so)
libs := -L$(intuition)/build -Wl,-rpath,/System/Libraries -l:intuition.so

build/$(name).o: src/$(name).c $(headers) $(intuition)/.ready
	@mkdir -p build
	$(CC) $(CPPFLAGS) $(flags) -std=c11 $(CFLAGS) -c $< -o $@

$(so): build/$(name).o src/exports.map $(sources) $(headers) $(dependencies)
	$(CXX) $(CPPFLAGS) $(flags) $(CXXFLAGS) -std=c++17 -pthread -shared $< $(sources) $(LDFLAGS) $(link) $(libs) -o $@

install: $(so)
	$(MAKE) -C "$(intuition)" DESTDIR="$(abspath $(DESTDIR)/)" install
	install -Dm644 $(so) "$(DESTDIR)/System/Libraries/$(name).so"
	@for header in $(headers); do install -Dm644 "$$header" "$(DESTDIR)/usr/$$header" || exit 1; done
