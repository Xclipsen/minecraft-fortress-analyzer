CC ?= gcc
CFLAGS ?= -O3 -fwrapv
CUBIOMES := vendor/cubiomes
SOURCES := $(CUBIOMES)/biomenoise.c $(CUBIOMES)/biomes.c \
	$(CUBIOMES)/finders.c $(CUBIOMES)/generator.c $(CUBIOMES)/layers.c \
	$(CUBIOMES)/noise.c $(CUBIOMES)/quadbase.c $(CUBIOMES)/util.c

.PHONY: all clean

all: build/find-soul-fortress

build/find-soul-fortress: src/find-soul-fortress.c $(SOURCES)
	mkdir -p build
	$(CC) $(CFLAGS) -I$(CUBIOMES) $^ -lm -o $@

clean:
	rm -rf build
