LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE           := dobby_prebuilt
LOCAL_SRC_FILES        := dobby/lib/arm64-v8a/libdobby.a
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/dobby/include
include $(PREBUILT_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE           := mod
LOCAL_SRC_FILES        := mod_damage_x100.cpp
LOCAL_STATIC_LIBRARIES := dobby_prebuilt
LOCAL_LDLIBS           := -llog
include $(BUILD_SHARED_LIBRARY)
