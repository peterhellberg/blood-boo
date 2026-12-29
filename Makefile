BLOOD ?= blood
VEX ?= vex
ROOT := $(dir $(lastword $(MAKEFILE_LIST)))
CART := $(ROOT)blood-boo.wasm

.PHONY: all build check run clean

all: build

build:
	BLOOD_CPU=no-simd128 $(BLOOD) build cart --emit cdylib --target wasm32-unknown -o $(CART)

check:
	$(BLOOD) test
	$(BLOOD) check
	$(BLOOD) lint

run: build
	$(VEX) -w $(CART)

clean:
	rm -f $(CART)
