.NOTPARALLEL:

HOST ?=

BOOST_VERSION ?= 1_90_0
PACKAGES = native/protobuf,native/cmake,native/python@3.14,native/git,native/_,native/make,native/cmake-toolchain,native/sed,icu4c,boost@$(BOOST_VERSION),zeromq,unbound,sodium,openssl,libiconv,zlib,protobuf
SIMPLYBS_HASH = 9b1e86953fde5827d903243fc230ad66d39b6de0

all: simplybs $(if $(HOST),sbs-build-$(HOST),)
	@if [ -z "$(HOST)" ]; then \
		echo "ERROR: HOST is not set"; \
		exit 1; \
	fi

.PHONY: simplybs sbs-build-% sbs-cleanup


sbs-cleanup:
	echo "sbs-cleanup is a no-op!"
	echo "We use global simplybs cache in ~/.cache/simplybs as well as ~/.local/share/simplybs"
	exit 1

simplybs:
	echo "simplybs is a no-op!"
	echo "Please install simplybs distribution to ~/.local/share/simplybs/repo"

sbs-build-%:
	cd ~/.local/share/simplybs/repo && go run . -host $* -package $(PACKAGES) -build
	cd ~/.local/share/simplybs/repo && go run . -host $* -package $(PACKAGES) -extract
	env HOST=$* ./gen_toolchain.cmake.sh /opt/_/$*/share/toolchain.cmake
