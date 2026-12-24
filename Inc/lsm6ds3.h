#ifndef LSM6DS3_H
#define LSM6DS3_H

#include <stdint.h>

#define LSM6DS3_ADDR         0x6A // SA0 tied to GND; 0x6B if tied to 3V3
#define LSM6DS3_WHO_AM_I_VAL 0x69 // the TR-C variant reads 0x6A

/* register map */
#define LSM6DS3_REG_WHO_AM_I 0x0F
#define LSM6DS3_REG_CTRL1_XL 0x10 // ODR_XL[7:4] | FS_XL[3:2] | BW_XL[1:0]
#define LSM6DS3_REG_CTRL2_G  0x11 // ODR_G[7:4] | FS_G[3:2] | FS_125[1]
#define LSM6DS3_REG_CTRL3_C  0x12 // BOOT | BDU | H_LACTIVE | PP_OD | SIM | IF_INC | BLE | SW_RESET
#define LSM6DS3_REG_INT1_CTRL 0x0D // bit 1 = DRDY_G, bit 0 = DRDY_XL
#define LSM6DS3_REG_STATUS   0x1E // bit 1 = GDA, bit 0 = XLDA
#define LSM6DS3_REG_OUTX_L_G 0x22 // gyro X,Y,Z then accel X,Y,Z, each little-endian

#define LSM6DS3_CTRL3_SW_RESET 0x01U
#define LSM6DS3_CTRL3_BDU      0x40U // hold a sample until both bytes are read
#define LSM6DS3_CTRL3_IF_INC   0x04U // burst reads step through the registers
#define LSM6DS3_STATUS_XLDA    0x01U
#define LSM6DS3_STATUS_GDA     0x02U

#define LSM6DS3_INT1_DRDY_XL 0x01U
#define LSM6DS3_INT1_DRDY_G  0x02U

/* ODR_XL[7:4] and ODR_G[7:4] share one encoding. Full scale stays at +/-2 g and
 * +/-250 dps (the zero bits below the ODR nibble), with the 400 Hz anti-alias filter. */
#define LSM6DS3_ODR_26HZ  0x20
#define LSM6DS3_ODR_52HZ  0x30
#define LSM6DS3_ODR_104HZ 0x40

/* Raw counts. At these ranges one count is 0.061 mg and 8.75 mdps. */
typedef struct {
  int16_t gx, gy, gz;
  int16_t ax, ay, az;
} lsm6ds3_sample_t;

#define LSM6DS3_ACCEL_MG(raw)  ((int32_t)(raw) * 61 / 1000)
#define LSM6DS3_GYRO_MDPS(raw) ((int32_t)(raw) * 875 / 100)

int lsm6ds3_read_id(uint8_t *id);

/* Reset the part and set block data update and burst auto-increment. Both
 * sensors stay powered down until lsm6ds3_start(). Returns 0, or -1 on a bus error. */
int lsm6ds3_init(void);

/* Start accel and gyro at one of the LSM6DS3_ODR_* rates and raise INT1 whenever
 * a new sample pair is ready. Can be called again to change the rate. */
int lsm6ds3_start(uint8_t odr);

/* Returns 1 when a fresh accel and gyro pair is waiting, 0 if not, -1 on a bus error. */
int lsm6ds3_data_ready(void);

/* One 12-byte burst. Returns 0 on success, -1 on a bus error. */
int lsm6ds3_read(lsm6ds3_sample_t *s);

#endif
