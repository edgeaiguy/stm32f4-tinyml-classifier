#include "lsm6ds3.h"
#include "i2c.h"

#define RESET_POLL_TRIES 100

int lsm6ds3_read_id(uint8_t *id) {
  return i2c_read_register(LSM6DS3_ADDR, LSM6DS3_REG_WHO_AM_I, id);
}

int lsm6ds3_init(void) {
  if (i2c_write_register(LSM6DS3_ADDR, LSM6DS3_REG_CTRL3_C, LSM6DS3_CTRL3_SW_RESET) != 0) return -1;

  /* The reset bit clears itself when the part has rebooted; configuring before that is ignored. */
  uint8_t ctrl3 = LSM6DS3_CTRL3_SW_RESET;
  for (int i = 0; i < RESET_POLL_TRIES && (ctrl3 & LSM6DS3_CTRL3_SW_RESET); i++) {
    if (i2c_read_register(LSM6DS3_ADDR, LSM6DS3_REG_CTRL3_C, &ctrl3) != 0) return -1;
  }
  if (ctrl3 & LSM6DS3_CTRL3_SW_RESET) return -1;

  return i2c_write_register(LSM6DS3_ADDR, LSM6DS3_REG_CTRL3_C,
                            LSM6DS3_CTRL3_BDU | LSM6DS3_CTRL3_IF_INC);
}

int lsm6ds3_start(uint8_t odr) {
  if (i2c_write_register(LSM6DS3_ADDR, LSM6DS3_REG_INT1_CTRL,
                         LSM6DS3_INT1_DRDY_XL | LSM6DS3_INT1_DRDY_G) != 0) return -1;
  if (i2c_write_register(LSM6DS3_ADDR, LSM6DS3_REG_CTRL1_XL, odr) != 0) return -1;
  return i2c_write_register(LSM6DS3_ADDR, LSM6DS3_REG_CTRL2_G, odr);
}

int lsm6ds3_data_ready(void) {
  uint8_t st;
  if (i2c_read_register(LSM6DS3_ADDR, LSM6DS3_REG_STATUS, &st) != 0) return -1;
  uint8_t both = LSM6DS3_STATUS_XLDA | LSM6DS3_STATUS_GDA;
  return (st & both) == both;
}

int lsm6ds3_read(lsm6ds3_sample_t *s) {
  uint8_t b[12];
  if (i2c_read_registers(LSM6DS3_ADDR, LSM6DS3_REG_OUTX_L_G, b, sizeof b) != 0) return -1;
  s->gx = (int16_t)((b[1] << 8) | b[0]);
  s->gy = (int16_t)((b[3] << 8) | b[2]);
  s->gz = (int16_t)((b[5] << 8) | b[4]);
  s->ax = (int16_t)((b[7] << 8) | b[6]);
  s->ay = (int16_t)((b[9] << 8) | b[8]);
  s->az = (int16_t)((b[11] << 8) | b[10]);
  return 0;
}
