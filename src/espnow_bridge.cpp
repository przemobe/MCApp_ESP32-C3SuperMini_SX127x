#ifdef WITH_ESPNOW_BRIDGE
// MeshCore's library build script does not include bridge sources.
#include <helpers/bridges/ESPNowBridge.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <atomic>

// On ESP32-C3, int32_t is long, but ESP-IDF's receive callback uses int.
namespace {
using MeshCoreReceiveCallback = void (*)(const uint8_t *, const uint8_t *, int32_t);
std::atomic<MeshCoreReceiveCallback> receive_callback{nullptr};

void receiveAdapter(const uint8_t *mac, const uint8_t *data, int len) {
  auto callback = receive_callback.load();
  if (callback) callback(mac, data, static_cast<int32_t>(len));
}

esp_err_t registerReceiveCallback(MeshCoreReceiveCallback callback) {
  receive_callback = callback;
  return esp_now_register_recv_cb(callback ? receiveAdapter : nullptr);
}
}

#define esp_now_register_recv_cb registerReceiveCallback
#include <helpers/bridges/ESPNowBridge.cpp>
#undef esp_now_register_recv_cb
#endif
