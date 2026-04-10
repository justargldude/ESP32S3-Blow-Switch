#pragma once

// Hardware pin mapping
#define PIN_I2S_SCK 42
#define PIN_I2S_WS 41
#define PIN_I2S_SD 2
#define PIN_RELAY 1

// I2S configuration
#define TAN_SO_LAY_MAU_HZ 16000UL
#define SO_MAU_BO_DEM_I2S 256U

// Blow detection configuration
#define HE_SO_BAO_BIEN_DO 0.003f
#define NGUONG_BAO_BIEN_DO 30000000.0f
#define THOI_GIAN_THOI_MS 350UL
#define THOI_GIAN_KHOA_MS 1000UL
#define SO_MAU_THOI_CAN_THIET ((TAN_SO_LAY_MAU_HZ * THOI_GIAN_THOI_MS) / 1000UL)

// Runtime/diagnostic configuration
#define THOI_GIAN_CHO_SERIAL_MS 3000UL
#define CHU_KY_DEBUG_MS 500UL
