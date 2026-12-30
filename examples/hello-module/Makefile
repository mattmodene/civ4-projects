# Makefile
#
# Purpose: build, check and stage the hello module against a pinned civ4-mod-loader release.
# Authors: Matt Modene (@mattmodene)
#
#   make fetch    clone the loader release into .loader/ (once; needs the network)
#   make          build build/hello-module.dll (the first build downloads the pinned compiler)
#   make check    the loader's gates on the DLL, its sources and its sidecar
#   make stage    write stage/play/, which civ4ml-manager can install from
#   make clean    delete build/ and stage/

# make and the loader's build rules cannot handle spaces: a path with one can write outside this folder.
ifneq ($(words $(CURDIR)),1)
$(error the folder path must not contain spaces: move this folder and try again)
endif

# ---- The pinned loader release. To move to another release, change all three. -----------------------------------
LOADER_URL    := https://github.com/mattmodene/civ4-mod-loader.git
LOADER_TAG    := v0.1.0
LOADER_COMMIT := 9bb18b9e76f3b592b596a1ff5f6f86ecef1fa2b7
LOADER        := .loader

MODULE := hello-module
SOURCE := module/hello_module.cpp
HEADERS := $(wildcard module/*.h module/*.hpp)

.DEFAULT_GOAL := build

.PHONY: fetch clean
fetch:
	@test -d $(LOADER) || git -c advice.detachedHead=false clone --depth 1 --branch $(LOADER_TAG) $(LOADER_URL) $(LOADER)
	@test "$$(git -C $(LOADER) rev-parse HEAD)" = "$(LOADER_COMMIT)" || { echo "$(LOADER) is not commit $(LOADER_COMMIT); delete it and run 'make fetch' again" >&2; exit 1; }
	@echo "civ4-mod-loader $(LOADER_TAG) is in $(LOADER)/"

clean:
	rm -rf build stage

# `clean` and `fetch` use nothing from the loader, so they skip everything below and work whatever .loader/ holds.
ifneq ($(filter-out clean fetch,$(or $(MAKECMDGOALS),build)),)

ifeq ($(wildcard $(LOADER)/mk/common.mk),)
# No loader yet: only `fetch` and `clean` work.
.PHONY: build check stage toolchain
build check stage toolchain:
	@echo "run 'make fetch' first" >&2; exit 1
else

# Check the pin BEFORE any file of the checkout is used.
ifneq ($(shell git -C $(LOADER) rev-parse HEAD),$(LOADER_COMMIT))
$(error $(LOADER) is not civ4-mod-loader $(LOADER_TAG) ($(LOADER_COMMIT)); delete it and run 'make fetch')
endif
ifneq ($(shell git -C $(LOADER) status --porcelain --untracked-files=no),)
$(error $(LOADER) has local changes; delete it and run 'make fetch')
endif

# ---- The loader's build kit --------------------------------------------------------------------------------------
LOADER_PREFIX := $(LOADER)/
include $(LOADER)/mk/common.mk
include $(LOADER)/mk/native-test-core.mk
.DEFAULT_GOAL := build

# The DLL: our source plus the loader's do-nothing DllMain. The DLL's name is the module's name.
$(eval $(call add_dll,$(MODULE),$(SOURCE) $(LOADER)/lib/fixkit/dllmain.cpp,))

# The sidecar checks run the module's source through the loader's own module host, on this machine.
LOADER_SRC            := $(LOADER)
SIDECAR_MANIFEST      := stage-manifest.txt
OPTION_READS_MANIFEST := stage-manifest.txt
include $(LOADER)/mk/sidecars.mk
$(eval $(call sd_module,$(MODULE),$(SOURCE),))

# The loader's stage checker, built for this machine.
include $(LOADER)/mk/stagecheck-sources.mk
STAGE_CHECK := build/stage-check
$(STAGE_CHECK): $(addprefix $(LOADER)/,$(STAGE_CHECK_SOURCES)) $(wildcard $(addprefix $(LOADER)/,$(STAGE_CHECK_HEADERS)))
	@mkdir -p $(dir $@)
	$(NATIVE_CXX) -std=c++20 -fno-exceptions -fno-rtti -O1 -I$(LOADER) -o $@ $(addprefix $(LOADER)/,$(STAGE_CHECK_SOURCES))

# ---- Targets -------------------------------------------------------------------------------------------------------
.PHONY: build check check-dll stage toolchain

build: $(DLLS)

toolchain: $(TC_STAMP)

check-dll: $(DLLS)
	python3 -I -B $(LOADER)/tools/check-imports.py --allow $(LOADER)/tools/import-allowlist.txt $(DLLS)
	python3 -I -B $(LOADER)/tools/check-no-ctors.py --tc-bin $(TC_BIN) $($(MODULE)_OBJS) $($(MODULE)_ARCHIVES)
	python3 -I -B $(LOADER)/tools/check-no-stl.py $(SOURCE) $(HEADERS)

check: check-dll check-sidecars check-option-reads
	@echo "check: all passed"

stage: $(DLLS) $(STAGE_CHECK) check
	bash tools/stage.sh $(LOADER) $(STAGE_CHECK) stage/play $(MODULE)

endif
endif
