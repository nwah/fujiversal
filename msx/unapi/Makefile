PRODUCT = unapi
PLATFORMS += msxrom

SRC_DIRS = src src/basic src/%PLATFORM%
PLATFORM_COMBOS = msxrom+=msx

# Pinned MekkoGX, fetched on first build. Its MSXROM_FLAGS is made `?=` so
# the -subtype=callext below survives.
MEKKOGX_URL ?= https://github.com/FozzTexx/MekkoGX.git
MEKKOGX_REF ?= c9442e0
CACHE_DIR   ?= _cache
MEKKOGX     ?= $(CACHE_DIR)/mekkogx-$(MEKKOGX_REF)

# The literal included path, so make can remake it on a fresh checkout.
$(MEKKOGX)/mekkogx/toplevel-rules.mk:
	mkdir -p $(dir $(MEKKOGX))
	rm -rf $(MEKKOGX).tmp
	git clone $(MEKKOGX_URL) $(MEKKOGX).tmp
	git -C $(MEKKOGX).tmp checkout --detach \
	  $$(git -C $(MEKKOGX).tmp rev-parse --verify --quiet '$(MEKKOGX_REF)^{commit}' \
	     || git -C $(MEKKOGX).tmp rev-parse --verify 'origin/$(MEKKOGX_REF)^{commit}')
	sed -i.orig 's/^MSXROM_FLAGS = /MSXROM_FLAGS ?= /' $(MEKKOGX).tmp/mekkogx/platforms/msxrom.mk
	mv $(MEKKOGX).tmp $(MEKKOGX)

# fujinet-lib's network, JSON and config calls, for FujiNet BASIC. Its MSX
# fuji_bus_call() calls fuji_unapi_call(), which fuji_call.c defines, so the
# BASIC commands enter the packet code directly, not through EXTBIO. Fetched
# here, not by version through MekkoGX: that looks for an msxrom build the
# release doesn't have.
FNLIB_VERSION ?= 5.1.1
FNLIB_DIR   ?= $(CACHE_DIR)/fujinet-lib-$(FNLIB_VERSION)
FUJINET_LIB  = $(FNLIB_DIR)/fujinet-msx-$(FNLIB_VERSION).lib
FNLIB_ZIP_URL = https://github.com/FujiNetWIFI/fujinet-lib/releases/download/v$(FNLIB_VERSION)/fujinet-lib-msx-$(FNLIB_VERSION).zip

# Included so make fetches it before MekkoGX goes looking for the library.
$(FNLIB_DIR)/fetched.mk:
	rm -rf $(FNLIB_DIR).tmp
	mkdir -p $(FNLIB_DIR).tmp
	curl -fsSL -o $(FNLIB_DIR).tmp/lib.zip $(FNLIB_ZIP_URL)
	cd $(FNLIB_DIR).tmp && unzip -q lib.zip && rm lib.zip
	touch $(FNLIB_DIR).tmp/fetched.mk
	rm -rf $(FNLIB_DIR) && mv $(FNLIB_DIR).tmp $(FNLIB_DIR)

include $(FNLIB_DIR)/fetched.mk

# Otherwise the clone rule above would be the default goal.
.DEFAULT_GOAL := all

include $(MEKKOGX)/mekkogx/toplevel-rules.mk

MSXROM_FLAGS = +msx -subtype=callext
MSX_EXTRA_DEPS = src/header/msx_rom_header.asm
# FujiNet BASIC's BSS sits in page 3 below where a disk ROM's work area can
# reach (see the top-level Makefile's check), and BASIC is fenced off below it.
LDFLAGS_EXTRA_MSXROM = -Ca-Isrc/header -create-app -m \
  -pragma-define:CRT_ORG_BSS=0xCC00
