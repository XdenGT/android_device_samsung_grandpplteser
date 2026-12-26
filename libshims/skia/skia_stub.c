/*
 * Stub libskia.so for legacy MTK camera blobs.
 *
 * Android 9 builds Skia as a static library (external/skia: libskia), so there
 * is no /system/lib/libskia.so. Legacy libcam.camadapter.so still carries a
 * DT_NEEDED entry for libskia.so, but it does not reference any Skia symbols.
 * This empty shared library satisfies the loader dependency only.
 */
int libskia_stub_present(void) {
    return 1;
}
