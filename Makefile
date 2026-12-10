#---------------------------------------------------------------------------------
# Root Makefile for boxart-nx
# Builds both sysmodule and frontend, and prepares out/ directory structure.
#---------------------------------------------------------------------------------

export DEVKITPRO ?= /opt/devkitpro
export DEVKITA64 ?= $(DEVKITPRO)/devkitA64
VERSION ?= 2.0.0
DIST_DIR ?= dist

.PHONY: all sysmodule frontend dist clean distclean

all: sysmodule frontend

dist: all
	@echo "=========================================="
	@echo "Packaging release zip (boxart-nx-v$(VERSION).zip)..."
	@echo "=========================================="
	@mkdir -p $(DIST_DIR)
	@cd out && zip -FSr ../$(DIST_DIR)/boxart-nx-v$(VERSION).zip atmosphere switch
	@echo "Done: $(DIST_DIR)/boxart-nx-v$(VERSION).zip"

sysmodule:
	@echo "=========================================="
	@echo "Building Sysmodule (libstratosphere MitM)..."
	@echo "=========================================="
	@$(MAKE) -C sysmodule

frontend:
	@echo "=========================================="
	@echo "Building Frontend (.nro)..."
	@echo "=========================================="
	@$(MAKE) -C frontend

clean:
	@echo "Cleaning all components..."
	@$(MAKE) -C sysmodule clean
	@$(MAKE) -C frontend clean
	@rm -rf out/atmosphere out/switch
