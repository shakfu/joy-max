ROOTDIR := $(shell pwd)
SRCDIR := $(ROOTDIR)/source
PROJECTS := $(SRCDIR)/projects
PKG_NAME = joy-max
MAX_VERSIONS := 8 9



# Code signing: "-" signs ad hoc. A "Developer ID Application: ..." identity
# is needed for notarize, with NOTARY_PROFILE a notarytool keychain profile.
SIGN_ID ?= -
NOTARY_PROFILE ?= joy-max
DIST := dist/$(PKG_NAME)
DIST_FILES := externals help docs examples patchers package-info.json README.md LICENSE

.phony: all build clean reset setup update-submodules link test sign dist notarize

all: build


build: reset
	@mkdir -p build && cd build && \
		cmake .. && \
		cmake --build . --config Release

test:
	@cd build && ctest --output-on-failure -R "dsp_graph|joy_lists|joy_code"

clean:
	@rm -rf externals/*

sign:
	@for f in externals/*.mxo; do \
		if [ "$(SIGN_ID)" = "-" ]; then \
			codesign --force --sign - "$$f"; \
		else \
			codesign --force --timestamp --options runtime --sign "$(SIGN_ID)" "$$f"; \
		fi \
	done

# Universal (arm64 + x86_64) externals, signed, zipped as a Max package.
# The Joy library ships at the path jm_stdlib_dir expects.
dist: reset
	@mkdir -p build && cd build && \
		cmake .. -DC74_BUILD_FAT=ON && \
		cmake --build . --config Release
	@$(MAKE) sign
	@rm -rf dist && mkdir -p $(DIST)/source/projects/joy
	@rsync -a --exclude .DS_Store $(DIST_FILES) $(DIST)/
	@rsync -a --exclude .DS_Store source/projects/joy/lib $(DIST)/source/projects/joy/
	@cd dist && ditto -c -k --norsrc --noextattr --keepParent $(PKG_NAME) $(PKG_NAME).zip
	@echo "dist/$(PKG_NAME).zip"

# Needs SIGN_ID set to a Developer ID identity when dist ran.
notarize:
	@xcrun notarytool submit dist/$(PKG_NAME).zip --keychain-profile "$(NOTARY_PROFILE)" --wait
	@for f in $(DIST)/externals/*.mxo; do xcrun stapler staple "$$f"; done
	@cd dist && rm $(PKG_NAME).zip && ditto -c -k --norsrc --noextattr --keepParent $(PKG_NAME) $(PKG_NAME).zip

reset: clean
	@rm -rf build

setup: update-submodules link
	$(call section,"setup complete")

update-submodules:
	$(call section,"updating git submodules")
	@git submodule init && \
		git submodule update

link:
	$(call section,"symlink to Max 'Packages' Directories")
	@for MAX_VERSION in $(MAX_VERSIONS); do \
		MAX_DIR="Max $${MAX_VERSION}" ; \
		PACKAGES="$(HOME)/Documents/$${MAX_DIR}/Packages" ; \
		PY_PACKAGE="$${PACKAGES}/$(PKG_NAME)" ; \
		if [ -d "$${PACKAGES}" ]; then \
			echo "symlinking to $${PY_PACKAGE}" ; \
			if ! [ -L "$${PY_PACKAGE}" ]; then \
				ln -s "$(ROOTDIR)" "$${PY_PACKAGE}" ; \
				echo "... symlink created" ; \
			else \
				echo "... symlink already exists" ; \
			fi \
		fi \
	done