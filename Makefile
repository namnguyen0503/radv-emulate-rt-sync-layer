CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra
PREFIX ?= $(HOME)/.local
LIB_DIR := $(PREFIX)/share/vk_rt_sync
MANIFEST_DIR := $(PREFIX)/share/vulkan/explicit_layer.d
CUR_DIR := $(CURDIR)

.PHONY: all test install uninstall clean

all: libvk_rt_sync_layer.so vk_rt_sync_layer.json

libvk_rt_sync_layer.so: vk_rt_sync_layer.c
	$(CC) $(CFLAGS) -shared -fPIC $< -o $@ -lpthread

vk_rt_sync_layer.json: vk_rt_sync_layer.json.in
	sed 's|@LIB_PATH@|$(CUR_DIR)/libvk_rt_sync_layer.so|g' $< > $@

test_vk_layer: test_vk_layer.c
	$(CC) $(CFLAGS) $< -o $@ -ldl

test: all test_vk_layer
	VK_ADD_LAYER_PATH="$(CUR_DIR)" VK_INSTANCE_LAYERS=VK_LAYER_RT_sync_fix RT_SYNC_MODE="compute,rp,pre" ./test_vk_layer

install: libvk_rt_sync_layer.so vk_rt_sync_layer.json.in
	mkdir -p "$(LIB_DIR)" "$(MANIFEST_DIR)"
	install -m 755 libvk_rt_sync_layer.so "$(LIB_DIR)/libvk_rt_sync_layer.so"
	sed 's|@LIB_PATH@|$(LIB_DIR)/libvk_rt_sync_layer.so|g' vk_rt_sync_layer.json.in > "$(MANIFEST_DIR)/vk_rt_sync_layer.json"
	@echo "Installed VK_LAYER_RT_sync_fix to $(MANIFEST_DIR)/vk_rt_sync_layer.json"

uninstall:
	rm -f "$(LIB_DIR)/libvk_rt_sync_layer.so" "$(MANIFEST_DIR)/vk_rt_sync_layer.json"

clean:
	rm -f libvk_rt_sync_layer.so vk_rt_sync_layer.json test_vk_layer
