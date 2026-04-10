#include <Arduino.h>
#include <ESP_I2S.h>
#include "cau_hinh.h"

I2SClass i2s;
int32_t i2s_buffer[SO_MAU_BO_DEM_I2S];

bool trang_thai_relay = false;
uint32_t khoa_den_ms = 0;
uint32_t so_mau_vuot_nguong = 0;

float bao_bien_do = 0.0f;

uint32_t abs32(int32_t gia_tri) {
  if (gia_tri == INT32_MIN) {
    return 2147483648UL;
  }
  return (gia_tri < 0) ? static_cast<uint32_t>(-gia_tri) : static_cast<uint32_t>(gia_tri);
}

void cap_nhat_relay() {
  digitalWrite(PIN_RELAY, trang_thai_relay ? HIGH : LOW);
}

void dao_trang_thai_relay() {
  trang_thai_relay = !trang_thai_relay;
  cap_nhat_relay();
  Serial.printf("[BLOW] Relay => %s\n", trang_thai_relay ? "ON" : "OFF");
}

bool khoi_tao_i2s() {
  i2s.setPins(PIN_I2S_SCK, PIN_I2S_WS, -1, PIN_I2S_SD, -1);
  const bool khoi_tao_ok = i2s.begin(
    I2S_MODE_STD,
    TAN_SO_LAY_MAU_HZ,
    I2S_DATA_BIT_WIDTH_32BIT,
    I2S_SLOT_MODE_MONO
  );

  if (!khoi_tao_ok) {
    return false;
  }
  return true;
}

void xu_ly_mau(int32_t mau_tho) {
  const float bien_do = static_cast<float>(abs32(mau_tho));
  bao_bien_do = HE_SO_BAO_BIEN_DO * bien_do + (1.0f - HE_SO_BAO_BIEN_DO) * bao_bien_do;

  const uint32_t bay_gio_ms = millis();

  if (bay_gio_ms < khoa_den_ms) {
    so_mau_vuot_nguong = 0;
    return;
  }

  if (bao_bien_do >= NGUONG_BAO_BIEN_DO) {
    so_mau_vuot_nguong++;

    if (so_mau_vuot_nguong >= SO_MAU_THOI_CAN_THIET) {
      dao_trang_thai_relay();
      khoa_den_ms = bay_gio_ms + THOI_GIAN_KHOA_MS;
      so_mau_vuot_nguong = 0;
    }
  } else {
    so_mau_vuot_nguong = 0;
  }
}

void doc_va_xu_ly_i2s() {
  int so_byte_san_sang = i2s.available();
  if (so_byte_san_sang <= 0) {
    return;
  }

  size_t so_byte_can_doc = static_cast<size_t>(so_byte_san_sang);
  if (so_byte_can_doc > sizeof(i2s_buffer)) {
    so_byte_can_doc = sizeof(i2s_buffer);
  }

  so_byte_can_doc -= (so_byte_can_doc % sizeof(int32_t));
  if (so_byte_can_doc == 0) {
    return;
  }

  const size_t so_byte_da_doc = i2s.readBytes(reinterpret_cast<char *>(i2s_buffer), so_byte_can_doc);
  const size_t so_mau_da_doc = so_byte_da_doc / sizeof(int32_t);

  static uint32_t bien_do_dinh = 0;
  static uint32_t lan_debug_cuoi_ms = 0;

  for (size_t chi_so = 0; chi_so < so_mau_da_doc; ++chi_so) {
    uint32_t bien_do_tuc_thoi = abs32(i2s_buffer[chi_so]);
    if (bien_do_tuc_thoi > bien_do_dinh) {
      bien_do_dinh = bien_do_tuc_thoi;
    }
    xu_ly_mau(i2s_buffer[chi_so]);
  }

  uint32_t bay_gio = millis();
  if (bay_gio - lan_debug_cuoi_ms >= CHU_KY_DEBUG_MS) {
    Serial.printf("[DBG] env=%.0f  peak=%lu  cnt=%lu/%lu  relay=%s\n",
                  bao_bien_do, bien_do_dinh, so_mau_vuot_nguong,
                  SO_MAU_THOI_CAN_THIET,
                  trang_thai_relay ? "ON" : "OFF");
    bien_do_dinh = 0;
    lan_debug_cuoi_ms = bay_gio;
  }
}

void setup() {
  Serial.begin(115200);

  uint32_t moc_cho_serial_ms = millis();
  while (!Serial && (millis() - moc_cho_serial_ms < THOI_GIAN_CHO_SERIAL_MS)) {
    delay(10);
  }

  pinMode(PIN_RELAY, OUTPUT);
  trang_thai_relay = false;
  cap_nhat_relay();

  if (!khoi_tao_i2s()) {
    Serial.println("I2S loi");
  }
}

void loop() {
  doc_va_xu_ly_i2s();
}
