/* AS3935.h
 * STM32 HAL C driver for AS3935 lightning detector (SPI only)
 * Converted and simplified from SparkFun_AS3935.
 *
 * SPI mode: Mode 1 (CPOL=0, CPHA=1), MSB first
 * Make sure the CS pin is configured as a GPIO output.
 */

#ifndef AS3935_H
#define AS3935_H

#include "stm32f4xx_hal.h"   // <-- change to your STM32 family header
#include <stdint.h>
#include <stdbool.h>

/* Register names */
enum AS3935_REG {
    AFE_GAIN = 0x00,
    THRESHOLD = 0x01,
    LIGHTNING_REG = 0x02,
    INT_MASK_ANT = 0x03,
    ENERGY_LIGHT_LSB = 0x04,
    ENERGY_LIGHT_MSB = 0x05,
    ENERGY_LIGHT_MMSB = 0x06,
    DISTANCE = 0x07,
    FREQ_DISP_IRQ = 0x08,
    CALIB_TRCO = 0x3A,
    CALIB_SRCO = 0x3B,
    RESET_LIGHT = 0x3C,
    CALIB_RCO = 0x3D
};

/* Masks */
enum AS3935_MASK {
    WIPE_ALL = 0x0,
    INT_MASK = 0xF,
    ENERGY_MASK = 0x1F,
    SPI_READ_M = 0x40,
    CALIB_MASK = 0x40,
    OSC_MASK = 0x1F,
    DISTANCE_MASK = 0x3F,
    DIV_MASK = 0x3F,
    NOISE_FLOOR_MASK = 0x8F,
    GAIN_MASK = 0xC1,
    STAT_MASK = 0xBF,
    DISTURB_MASK = 0xDF,
    LIGHT_MASK = 0xCF,
    SPIKE_MASK = 0xF0,
    THRESH_MASK = 0xF0,
    CAP_MASK = 0xF0,
    POWER_MASK = 0xFE
};

/* Interrupt/status codes */
typedef enum {
    NOISE_TO_HIGH = 0x01,
    DISTURBER_DETECT = 0x04,
    LIGHTNING = 0x08
} lightningStatus;

/* Useful constants */
#define AS3935_INDOOR  0x12
#define AS3935_OUTDOOR 0x0E
#define AS3935_DIRECT_COMMAND 0x96
#define AS3935_UNKNOWN_ERROR  0xFF

/* Public API */
bool     AS3935_Init_SPI(SPI_HandleTypeDef *hspi, GPIO_TypeDef *cs_port, uint16_t cs_pin, uint32_t timeout_ms);
void     AS3935_PowerDown(void);
bool     AS3935_WakeUp(void);
bool     AS3935_CalibrateOsc(void);
void     AS3935_ResetSettings(void);

void     AS3935_SetIndoorOutdoor(uint8_t setting);
uint8_t  AS3935_ReadIndoorOutdoor(void);

void     AS3935_WatchdogThreshold(uint8_t sensitivity);
uint8_t  AS3935_ReadWatchdogThreshold(void);

void     AS3935_SetNoiseLevel(uint8_t floor);
uint8_t  AS3935_ReadNoiseLevel(void);

void     AS3935_SpikeRejection(uint8_t spSensitivity);
uint8_t  AS3935_ReadSpikeRejection(void);

void     AS3935_LightningThreshold(uint8_t strikes);
uint8_t  AS3935_ReadLightningThreshold(void);

void     AS3935_ClearStatistics(bool clearStat);
uint8_t  AS3935_ReadInterruptReg(void);
void     AS3935_MaskDisturber(bool state);
uint8_t  AS3935_ReadMaskDisturber(void);

void     AS3935_ChangeDivRatio(uint8_t divisionRatio);
uint8_t  AS3935_ReadDivRatio(void);

uint8_t  AS3935_DistanceToStorm(void);
void     AS3935_DisplayOscillator(bool state, uint8_t osc);
void     AS3935_TuneCap(uint8_t farad);
uint8_t  AS3935_ReadTuneCap(void);
uint32_t AS3935_LightningEnergy(void);

/* Low-level helpers */
uint8_t  AS3935_ReadRegister(uint8_t reg);
void     AS3935_WriteRegisterMasked(uint8_t reg, uint8_t mask, uint8_t bits, uint8_t startPosition);

#endif /* AS3935_H */
