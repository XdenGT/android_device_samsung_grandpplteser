#
# Stub libskia.so: legacy libcam.camadapter.so has an unused DT_NEEDED on it.
#
LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_SRC_FILES := skia_stub.c
LOCAL_MODULE := libskia_stub
LOCAL_MODULE_STEM := libskia
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_MODULE_PATH := $(TARGET_OUT_SHARED_LIBRARIES)
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
