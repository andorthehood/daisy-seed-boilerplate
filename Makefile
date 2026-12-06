# Board selection (seed is the default).
BOARD ?= seed
ifneq ($(BOARD),seed)
ifneq ($(BOARD),field)
$(error Unsupported BOARD '$(BOARD)'. Use seed or field.)
endif
endif

# Each board has its own firmware and board object, so switching boards is incremental.
TARGET = bypass_$(BOARD)
CPP_SOURCES = src/main.cpp src/boards/$(BOARD).cpp

# Library Locations
# DAISYSP_DIR ?= libs/DaisySP
LIBDAISY_DIR ?= libs/libDaisy

# Core location, and generic Makefile.
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile

# Build libraries
.PHONY: build_libs
build_libs:
	$(MAKE) clean -C $(LIBDAISY_DIR)
	$(MAKE) -C $(LIBDAISY_DIR)
	# $(MAKE) clean -C libs/DaisySP
	# $(MAKE) -C libs/DaisySP

# Build and program
.PHONY: build_and_program
build_and_program:
	$(MAKE) clean
	$(MAKE)
	$(MAKE) program

# Build and program via DFU
.PHONY: build_and_program_dfu
build_and_program_dfu:
	$(MAKE) clean
	$(MAKE)
	$(MAKE) program-dfu
