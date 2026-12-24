# Device Tree — Samsung Galaxy J2 Prime / Grand Prime Plus (grandpplteser, SM-G532F)

Bu ağaç, LineageOS 16.0 (Android 9 Pie) için `grandpplteser` / SM-G532F (tek SIM)
hedefinin **staging** device tree'sidir. Kaynak ağaç
`/home/aden/android/los16_refs/device_grandppltedx` (`lineage-15.1`,
`41c6705b395ccb722a1c9a335189e1de680e879f`) olup git geçmişi taşınmamıştır;
yeni bir repo olarak GitHub `XdenGT` hesabına push edilmek üzere hazırlanmıştır.

> Durum: Base repo sync tamamlandı (2026-12-24 16:23:45, rc=0). Oturum 4’te
> vendor staging oluşturuldu ve ilk build denemesi başlatıldı. Aşağıdaki
> "Eksikler" bölümü hâlâ geçerli; build/ilk hata ayrıntısı plan ve
> `refs-notes.md` §11’de.

## Yapılan uyarlamalar

### Kimlik ve yollar
- `lineage.mk` → `lineage_grandpplteser.mk`; `AndroidProducts.mk` bu dosyayı gösterir.
- `PRODUCT_DEVICE` / `PRODUCT_NAME` → `grandpplteser`, `PRODUCT_MODEL` → `SM-G532F`,
  `PRODUCT_BRAND` → `Samsung`, `PRODUCT_RELEASE_NAME` → `grandpplteser`.
- `PRIVATE_BUILD_DESC` → `grandpplteser-user 6.0.1 MMB29T G532FXWU1ASB1 release-keys`.
- `device/samsung/grandpplteser`, `kernel/samsung/grandpplteser`,
  `vendor/samsung/grandpplteser` yolları; `Android.mk` filtreleri, `extract-files.sh`,
  `setup-makefiles.sh`, `vendorsetup.sh`, `rootdir/Android.mk` ve sepolicy yorumları.
- `init/init_grandpplte.cpp` varyant tablosu yalnızca SM-G532F / `grandpplteser`
  ile bırakıldı. Çalışma zamanında `ro.product.name=grandpplteser`,
  `ro.product.device=grandpplte` (stok Samsung davranışı) yazılır; build
  `PRODUCT_DEVICE` değeri `grandpplteser`'dir.

### Tek SIM
- `SIM_COUNT := 1`.
- `configs/manifest.xml`: `radio@1.0` (IRadio/ISap) ve `radio.deprecated@1.0`
  (IOemHook) için `slot2` instance'ları kaldırıldı.
- `system.prop`: `rild.libpath2` ve `ro.gemini.smart_sim_switch` kaldırıldı.
- `init/init_grandpplte.cpp`: `init_dual()`, `/proc/simslot_count` okuma ve
  okunamazsa dual'a düşen fallback kaldırıldı; `init_single()` sabit.
  `persist.radio.multisim.config`, `ro.mtk_gemini_support`,
  `ro.mediatek.gemini_support` ve `persist.radio.gemini_support` yazılmıyor.
- `configs/init/init.vendor.rilchip.rc`: `ril-daemon1` servisi kaldırıldı.
- `rootdir/init.rilcommon.rc`: RIL ordering / `ril-daemon1-delay` blokları kaldırıldı.
- `proprietary-files.txt`: `lib/libsec-ril-dsds.so` kaldırıldı.

### Audio
- `BoardConfig.mk`: `USE_XML_AUDIO_POLICY_CONF := 0`.
- `configs/audio/audio_policy.conf` (FM tuner input dâhil) korunur ve
  `/system/etc/audio_policy.conf` altına kopyalanır.
- `configs/audio/audio_policy_configuration.xml` silindi; `device.mk` içindeki
  kopyalama satırları kaldırıldı. `a2dp` / `usb` / `r_submix` XML parçaları ve
  `audio_effects.xml` duruyor.
- `device.mk`: `android.hardware.audio@2.0-impl`,
  `android.hardware.audio@2.0-service` ve
  `android.hardware.audio.effect@2.0-impl` paketleri kullanılıyor.
  **4.0'a çıkılmayacak.**
- Manifest'te `android.hardware.audio@2.0` ve `android.hardware.audio.effect@2.0`.

### Camera
- `TARGET_HAS_LEGACY_CAMERA_HAL1 := true`.
- `TARGET_USES_NON_TREBLE_CAMERA` (Oreo-only) kaldırıldı.
- `system.prop`: `camera.hal1.packagelist=com.android.camera,org.lineageos.snap,com.whatsapp`
  (≤ 91 karakter) ve `media.stagefright.legacyencoder=true`.
- Manifest: `android.hardware.camera.provider@2.4`, `legacy/0`.
- `device.mk`: `android.hardware.camera.provider@2.4-impl-legacy` ve
  `android.hardware.camera.provider@2.4-service`.

### Wi-Fi
- Legacy `wpa_supplicant` Pie'da yok; HIDL kullanılıyor:
  `android.hardware.wifi@1.0-service`, `wifi.supplicant@1.1`,
  `wifi.hostapd@1.0`.
- `wpa_supplicant` ve `hostapd` binary'leri HIDL servislerini sağlıyor;
  `device.mk` içinde mevcut.
- `WIFI_DRIVER_STATE_CTRL_PARAM=/dev/wmtWifi`, `ON=1`, `OFF=0` korunuyor.

### system.prop
- `ro.sys.sdcardfs=true` (önceki `0` kaldırıldı).
- `camera.hal1.packagelist=com.android.camera,org.lineageos.snap,com.whatsapp`.
- `media.stagefright.legacyencoder=true`.
- `lineage.updater.uri` (grandppltedx Oreo OTA adresi) kaldırıldı.

### HIDL manifest — boot-minimum
`configs/manifest.xml` boot-minimum sete indirildi; ikinci faz HAL'ler
listeden çıkarıldı (device.mk paketleri ileride geri eklemek için duruyor).

İçeride:
- `audio@2.0`, `audio.effect@2.0`
- `camera.provider@2.4` (`legacy/0`)
- `configstore@1.1`
- `gatekeeper@1.0`
- `graphics.allocator@2.0`
- `graphics.composer@2.1`
- `graphics.mapper@2.0` (`passthrough arch="32"`)
- `health@2.0`
- `keymaster@3.0`
- `light@2.0`
- `power@1.0`
- `usb@1.0` (ADB/USB için)
- `wifi@1.0`, `wifi.supplicant@1.1`, `wifi.hostapd@1.0`

İkinci faz (manifest'ten çıkarıldı, ileride eklenecek):
`sensors`, `memtrack`, `drm`, `radio`, `gnss`, `bluetooth`, `broadcastradio`,
`cas`, `media.omx`, `thermal`, `vibrator`.
Araştırma `camera.provider` ve `wifi`'ı ikinci fazda listelese de staging
revizyonu gereği bu ikisi şimdilik manifestte tutuldu.

Not: `DEVICE_MANIFEST_FILE` non-Treble'da
`/system/vendor/etc/vintf/manifest.xml` altına kurulur; `/vendor` symlink'i
kullanılır. `DEVICE_MATRIX_FILE` non-Treble'da zorunlu değildir; manifest
kapatılamaz.

### BoardConfig / mimari
- `TARGET_ARCH := arm`, `TARGET_ARCH_VARIANT := armv7-a-neon`,
  `TARGET_CPU_ABI := armeabi-v7a`; boş `TARGET_2ND_*` satırları kaldırıldı.
- `TARGET_COPY_OUT_VENDOR := system/vendor`; `device.mk` içinde
  `PRODUCT_FULL_TREBLE_OVERRIDE := false`.
- `TARGET_USES_HWC2 := true` (`TARGET_USES_HWC2ON1ADAPTER` kaldırıldı).
- `BOARD_VNDK_VERSION` **set edilmedi**.
- `BOARD_USES_METADATA_PARTITION` **set edilmedi**.
- `TARGET_USES_VULKAN` **yok**.
- `BOARD_PROVIDES_LIBRIL` kaldırıldı; AOSP `libril`/`rild` kaynaktan build
  ediliyor (Oreo vendor’da prebuilt `libril`/`rild` yok; CM13 çifti Android 6).
- `TARGET_PROCESS_SDK_VERSION_OVERRIDE += /system/bin/cameraserver=22 /system/bin/mediaserver=22`
  (gerekirse `audioserver=22`, `rild=22`).
- `TARGET_KERNEL_SOURCE := kernel/samsung/grandpplteser`;
  `TARGET_KERNEL_CONFIG := grandpplteser_defconfig`.
- `proprietary-files.txt` içinden `lib64/libSecMMCodec.so` kaldırıldı (32-bit hedef).

### TARGET_LD_SHIM_LIBS — gerçek kurulum yolları
Vendor tree `proprietary-files`/`Android.mk` ve device tree modüllerine göre
kontrol edildi:

- `libui_ext`, `libgui_ext` → `/system/vendor/lib` (device tree'de
  `LOCAL_PROPRIETARY_MODULE := true`).
- `audio.primary.mt6737t` → `/system/lib/hw/audio.primary.mt6737t.so`
  (vendor makefile `proprietary/lib` → `/system/lib`).
- `libdpframework` → `/system/vendor/lib/libdpframework.so`
  (vendor makefile `proprietary/vendor` → `/system/vendor`).
- `libcam_utils` → `/system/lib/libcam_utils.so` (runtime kopyası);
  vendor `Android.mk` ayrıca proprietary prebuilt tanımlıyor.
- `mtk_agpsd`, `thermal` → `/system/bin`; `libaudio-ril`,
  `libcam.utils.sensorlistener`, `libmmsdkservice.feature`,
  `libaudio_param_parser`, `liblog` → `/system/lib` (doğru).
- `/system/lib64` girdisi yok.

### Sepolicy
- grandppltedx sepolicy'si olduğu gibi taşındı; Lenovo Treble tarzı sepolicy
  karıştırılmadı. Yalnızca `grandppltedx` → `grandpplteser` yorumları güncellendi.
- İlk boot permissive; enforcing ayrı iş paketi.
- SELinux `map` izni 3.18 kernelde yok; **boot blocker değil** (kernel tanımadığı
  izni yok sayarak Pie politikasını yükler). Enforcing aşamasında `classmap.h` +
  `hooks.c` ile eklenecek.

### patches/
- Oreo (`lineage-15.1`) patch seti olduğu gibi korundu.
- **Bu patch'ler Pie için yeniden uyarlanacak / rebase edilecek.** Build öncesi
  `patches/install.sh` çalıştırılmamalıdır. Ayrıntı için `patches/README`.

## Eksikler / build öncesi doğrulanacaklar

1. **Kernel defconfig adı** `grandpplteser_defconfig`; kernel build'i henüz
   denenmedi.
2. **`patches/` Pie rebase** yapılmadı.
3. **Sepolicy:** Pie vold/sdcardfs/adoptable storage ve yeni HAL servisleri için
   ek kurallar gerekebilir; ilk boot permissive.
4. **Vendor tree** Oturum 4’te oluşturuldu: `los16_vendor_staging/grandpplteser`.
   Oreo vendor tabanı, tek SIM ve 32-bit temizliği, `libsecril-client` eklendi.
   Ayrıntı vendor README ve `refs-notes.md` §11.
5. **`ro.mtk_sim_hot_swap=1` ve `ro.mtk_shared_sdcard=1`** adoptable storage /
   tek SIM davranışı için gözden geçirilmeli.
6. Çalışma zamanında `ro.product.device=grandpplte` (stok uyumu) yazılır; hedef
   `PRODUCT_DEVICE=grandpplteser`. Bu farkın istenen davranış olduğu teyit edilmeli.
7. 64-bit referanslardan gelebilecek diğer `lib64` izleri build sırasında taranmalı.
8. Yeni HIDL servis paketleri eklendi; yine de build sırasında
   `PRODUCT_PACKAGES` ve manifest uyumu doğrulanmalı.
9. `health@2.0` / `configstore@1.1` / `keymaster@3.0` / `gatekeeper@1.0`
   servislerinin ilk boot'ta gerçekten başladığı logcat'ten teyit edilmeli.

## Kaynaklar
- Referans device tree: `/home/aden/android/los16_refs/device_grandppltedx`
  (`lineage-15.1`, `41c6705b`).
- Kernel staging: `/home/aden/android/los16_kernel_staging/grandpplteser`
  (kaynak: grandppltedx `main`, 3.18.53).
- Plan ve notlar: `E:\LOS16\LOS16-plan.md`, `E:\LOS16\02-REFS\refs-notes.md`.

## Oturum 4 — vendor staging ve ilk build

- Vendor staging: `/home/aden/android/los16_vendor_staging/grandpplteser`
  (Oreo `vendor_grandppltedx` tabanı; 750 proprietary dosyası).
- `libsec-ril-dsds.so`, `lib64/` ve `lib64` kopyalama satırı kaldırıldı.
- CM13 vendor’dan 32-bit `libsecril-client.so` eklendi; vendor `Android.mk`
  içinde `/system/lib`’e kuran prebuilt modül olarak tanımlandı.
- `libcam.client`, `libcam_utils` → `/system/lib`; `libion_mtk`,
  `libdpframework` → `/system/vendor/lib`. Bu dördü `PRODUCT_PACKAGES`’e alındı
  ve `PRODUCT_COPY_FILES`’dan çıkarıldı.
- İlk build `breakfast grandpplteser` sonrası `mka bacon -j4` ile başlatıldı;
  ilk hata `libril` modülünün bulunmamasıydı. `BOARD_PROVIDES_LIBRIL := true`
  kaldırılarak AOSP `libril`/`rild` kaynaktan build edilecek şekilde düzeltildi.
- İkinci build `libinit_grandpplte` derlemesinde `system/core/init` C++17
  başlıkları nedeniyle (`std::variant`, `std::is_same_v`) durdu. `init/Android.mk`
  içine `LOCAL_CPP_STD := experimental` eklendi.
- Üçüncü deneme `ckati` SIGHUP ile ortam kaynaklı düştü; build-4 `setsid` ile
  yeniden başlatıldı. Build-4 `power.mt6737t` derlemesinde durdu: Pie `power.h`
  artık `POWER_HINT_SET_PROFILE` / `POWER_FEATURE_SUPPORTED_PROFILES` /
  `getFeature` içermiyor. `mtk/power/power.c` Pie hintlerine uyarlandı
  (`LOW_POWER`, `SUSTAINED_PERFORMANCE`, `VR_MODE`).
- `device.mk` içinde tanımı olmayan `libshim_nv21e_camera` ve `libshim_vt`
  paketleri kaldırıldı; `libshim_nv21e_camera` zaten `libshim_camera`
  kaynağına dâhil, `libshim_vt` için kaynak yok. Build-6, 9% civarında
  sepolicy’de durdu: `hostapd.te:9: unknown type hostapd`. Pie’da hostapd
  domain’i `hal_wifi_hostapd_default`; `hostapd.te`, `shell.te`, `init.te`,
  `system_server.te` içindeki tüm `hostapd` / `hostapd_exec` referansları
  yeni domaine çevrildi. Build-7, `meta_tst.te:88: unknown type vold_socket`
  ile durdu; Pie’da `vold_socket` yok. `meta_tst.te`, `sdcardd.te` ve
  `file_contexts` içindeki aktif referanslar kaldırıldı. Build-8,
  `Error while expanding policy` / 73 neverallow ihlali ile durdu. İlk
  permissive boot için build script’te geçici `SELINUX_IGNORE_NEVERALLOWS=true`
  kullanılıyor; enforcing öncesi kaldırılmalı. Build-9 PID 8363,
  `build-9-20261224-1744.log` ile devam ediyor.
- GitHub push, SSH anahtarı/HTTPS kimlik bilgisi olmadığı için tamamlanamadı;
  ayrıntı `refs-notes.md` §11.
- `device.mk` içindeki bazı Oreo paketleri Pie’da modülsüz ve vendor blob’u da
  yok: `SamsungStk`, `libem_sensor_jni`, `libepos`, `libnl_2`, `libstlport`.
  `libfmcust`, `libnvram`, `libperfservicenative` vendor blob’u olarak
  kopyalanıyor; ayrı modül gerekmiyor. Bunlar build’i durdurmuyor, runtime
  eksikleri olarak not edildi.
