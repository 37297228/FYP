/* AS3935.c
 * SPI-only STM32 HAL driver for AS3935 lightning detector
 * Derived from SparkFun_AS3935 Arduino library
 */

#include "AS3935.h"

static SPI_HandleTypeDef *as_spi = NULL;
static GPIO_TypeDef *as_cs_port = NULL;
static uint16_t as_cs_pin = 0;
static uint32_t as_timeout = 100;

/* Internal helpers */
static void _cs_low(void)
{
	HAL_GPIO_WritePin(as_cs_port, as_cs_pin, GPIO_PIN_RESET);
}

static void _cs_high(void)
{
	HAL_GPIO_WritePin(as_cs_port, as_cs_pin, GPIO_PIN_SET);
}

static uint8_t _readRegister_raw(uint8_t reg)
{
    uint8_t tx[2] = { (uint8_t)(reg | SPI_READ_M), 0x00 };
    uint8_t rx[2] = {0,0};

    _cs_low();
    HAL_SPI_TransmitReceive(as_spi, tx, rx, 2, as_timeout);
    _cs_high();

    // Original SparkFun library toggled CS to finalize transaction
    _cs_low();
    _cs_high();

    return rx[1];
}

static void _writeRegister_raw(uint8_t reg, uint8_t value)
{
    uint8_t tx[2] = { reg, value };
    _cs_low();
    HAL_SPI_Transmit(as_spi, tx, 2, as_timeout);
    _cs_high();
}

/* Public API --------------------------------------------------------- */
bool AS3935_Init_SPI(SPI_HandleTypeDef *hspi, GPIO_TypeDef *cs_port, uint16_t cs_pin, uint32_t timeout_ms)
{
    if (!hspi || !cs_port) return false;
    as_spi = hspi;
    as_cs_port = cs_port;
    as_cs_pin = cs_pin;
    as_timeout = timeout_ms ? timeout_ms : 100;

    _cs_high();
    HAL_Delay(4);
    return true;
}

uint8_t AS3935_ReadRegister(uint8_t reg)
{
    return _readRegister_raw(reg);
}

void AS3935_WriteRegisterMasked(uint8_t reg, uint8_t mask, uint8_t bits, uint8_t startPosition)
{
    uint8_t current = _readRegister_raw(reg);
    current &= mask;
    current |= (uint8_t)(bits << startPosition);
    _writeRegister_raw(reg, current);
}

/* Functions ---------------------------------------------------------- */
void AS3935_PowerDown(void)
{
    AS3935_WriteRegisterMasked(AFE_GAIN, POWER_MASK, 1, 0);
}

bool AS3935_CalibrateOsc(void)
{
    AS3935_WriteRegisterMasked(CALIB_RCO, WIPE_ALL, AS3935_DIRECT_COMMAND, 0);
    AS3935_DisplayOscillator(true, 2);
    HAL_Delay(2);
    AS3935_DisplayOscillator(false, 2);

    uint8_t srco = AS3935_ReadRegister(CALIB_SRCO);
    uint8_t trco = AS3935_ReadRegister(CALIB_TRCO);

    srco = (srco & CALIB_MASK) >> 6;
    trco = (trco & CALIB_MASK) >> 6;

    return (!srco && !trco);
}

bool AS3935_WakeUp(void)
{
    AS3935_WriteRegisterMasked(AFE_GAIN, POWER_MASK, 0, 0);
    return AS3935_CalibrateOsc();
}

void AS3935_SetIndoorOutdoor(uint8_t setting)
{
    if (setting != AS3935_INDOOR && setting != AS3935_OUTDOOR) return;
    AS3935_WriteRegisterMasked(AFE_GAIN, GAIN_MASK, setting, 1);
}

uint8_t AS3935_ReadIndoorOutdoor(void)
{
    uint8_t regVal = AS3935_ReadRegister(AFE_GAIN);
    return (regVal & ~GAIN_MASK) >> 1;
}

void AS3935_WatchdogThreshold(uint8_t sensitivity)
{
    if (sensitivity > 10) return;
    AS3935_WriteRegisterMasked(THRESHOLD, THRESH_MASK, sensitivity, 0);
}

uint8_t AS3935_ReadWatchdogThreshold(void)
{
    uint8_t v = AS3935_ReadRegister(THRESHOLD);
    return (v & ~THRESH_MASK);
}

void AS3935_SetNoiseLevel(uint8_t floor)
{
    if (floor > 7) return;
    AS3935_WriteRegisterMasked(THRESHOLD, NOISE_FLOOR_MASK, floor, 4);
}

uint8_t AS3935_ReadNoiseLevel(void)
{
    uint8_t v = AS3935_ReadRegister(THRESHOLD);
    return ((v & ~NOISE_FLOOR_MASK) >> 4);
}

void AS3935_SpikeRejection(uint8_t spSensitivity)
{
    if (spSensitivity > 15) return;
    AS3935_WriteRegisterMasked(LIGHTNING_REG, SPIKE_MASK, spSensitivity, 0);
}

uint8_t AS3935_ReadSpikeRejection(void)
{
    uint8_t v = AS3935_ReadRegister(LIGHTNING_REG);
    return (v & ~SPIKE_MASK);
}

void AS3935_LightningThreshold(uint8_t strikes)
{
    uint8_t bits;
    if (strikes == 1) bits = 0;
    else if (strikes == 5) bits = 1;
    else if (strikes == 9) bits = 2;
    else if (strikes == 16) bits = 3;
    else return;
    AS3935_WriteRegisterMasked(LIGHTNING_REG, LIGHT_MASK, bits, 4);
}

uint8_t AS3935_ReadLightningThreshold(void)
{
    uint8_t regVal = AS3935_ReadRegister(LIGHTNING_REG);
    regVal = (regVal & ~LIGHT_MASK) >> 4;
    switch (regVal) {
        case 0: return 1;
        case 1: return 5;
        case 2: return 9;
        case 3: return 16;
        default: return regVal;
    }
}

void AS3935_ClearStatistics(bool clearStat)
{
    if (!clearStat) return;
    AS3935_WriteRegisterMasked(LIGHTNING_REG, STAT_MASK, 1, 6);
    AS3935_WriteRegisterMasked(LIGHTNING_REG, STAT_MASK, 0, 6);
    AS3935_WriteRegisterMasked(LIGHTNING_REG, STAT_MASK, 1, 6);
}

uint8_t AS3935_ReadInterruptReg(void)
{
    HAL_Delay(2);
    uint8_t val = AS3935_ReadRegister(INT_MASK_ANT);
    return val & INT_MASK;
}

void AS3935_MaskDisturber(bool state)
{
    AS3935_WriteRegisterMasked(INT_MASK_ANT, DISTURB_MASK, (state ? 1 : 0), 5);
}

uint8_t AS3935_ReadMaskDisturber(void)
{
    uint8_t v = AS3935_ReadRegister(INT_MASK_ANT);
    return ((v & ~DISTURB_MASK) >> 5);
}

void AS3935_ChangeDivRatio(uint8_t divisionRatio)
{
    uint8_t bits;
    switch (divisionRatio) {
        case 16: bits = 0; break;
        case 32: bits = 1; break;
        case 64: bits = 2; break;
        case 128: bits = 3; break;
        default: return;
    }
    AS3935_WriteRegisterMasked(INT_MASK_ANT, DIV_MASK, bits, 6);
}

uint8_t AS3935_ReadDivRatio(void)
{
    uint8_t val = (AS3935_ReadRegister(INT_MASK_ANT) & ~DIV_MASK) >> 6;
    switch (val) {
        case 0: return 16;
        case 1: return 32;
        case 2: return 64;
        case 3: return 128;
        default: return AS3935_UNKNOWN_ERROR;
    }
}

uint8_t AS3935_DistanceToStorm(void)
{
    return AS3935_ReadRegister(DISTANCE) & DISTANCE_MASK;
}

void AS3935_DisplayOscillator(bool state, uint8_t osc)
{
    if (osc < 1 || osc > 3) return;
    uint8_t pos = 4 + osc; // positions 5..7
    AS3935_WriteRegisterMasked(FREQ_DISP_IRQ, OSC_MASK, state ? 1 : 0, pos);
}

void AS3935_TuneCap(uint8_t farad)
{
    if (farad > 120 || (farad % 8) != 0) return;
    AS3935_WriteRegisterMasked(FREQ_DISP_IRQ, CAP_MASK, farad / 8, 0);
}

uint8_t AS3935_ReadTuneCap(void)
{
    uint8_t val = AS3935_ReadRegister(FREQ_DISP_IRQ);
    return (val & ~CAP_MASK) * 8;
}

uint32_t AS3935_LightningEnergy(void)
{
    uint32_t energy = AS3935_ReadRegister(ENERGY_LIGHT_MMSB) & ENERGY_MASK;
    energy = (energy << 8) | AS3935_ReadRegister(ENERGY_LIGHT_MSB);
    energy = (energy << 8) | AS3935_ReadRegister(ENERGY_LIGHT_LSB);
    return energy;
}

void AS3935_ResetSettings(void)
{
    AS3935_WriteRegisterMasked(RESET_LIGHT, WIPE_ALL, AS3935_DIRECT_COMMAND, 0);
}
