# bmp280-i2c-driver

A Linux I2C client driver for the Bosch BMP280 temperature and pressure sensor, written from scratch as an out-of-tree kernel module. Readings are exposed to userspace through sysfs.

Built and tested on a Raspberry Pi 4B running a custom Buildroot image (kernel 6.12.61-v8).

## What it does

- Registers as an I2C driver and binds to a BMP280 on the I2C bus.
- On `probe()`: checks the chip ID (`0x58`), resets the sensor, writes the control and config registers, reads them back to confirm, and loads the factory calibration data.
- Applies the BMP280 compensation formulas from the datasheet to turn raw ADC values into real temperature and pressure.
- Exposes two read-only sysfs attributes:

| Attribute     | Description          |
|---------------|----------------------|
| `temperature` | Compensated temperature |
| `pressure`    | Compensated pressure    |

## Hardware

- Raspberry Pi 4B
- BMP280 breakout module (I2C mode)

### Wiring

| BMP280 pin | Raspberry Pi 4B pin        |
|------------|----------------------------|
| VCC        | Pin 1 (3.3V)               |
| GND        | Pin 9 (GND)                |
| SDA        | Pin 3 (GPIO2 / I2C1 SDA)   |
| SCL        | Pin 5 (GPIO3 / I2C1 SCL)   |

Use **3.3V**, not 5V. If your module has `SDO` and `CSB` pins, tie `SDO` to GND (address `0x76`) and `CSB` to 3.3V (selects I2C mode). Many modules already do this on the board.

Enable I2C on the Pi by adding this to `config.txt`:

```
dtparam=i2c_arm=on
```

Check the sensor is visible:

```
i2cdetect -y 1
```

You should see `76` in the grid.

## Build

This is an out-of-tree module, so it needs a kernel build tree that matches the kernel running on the Pi.

```
make KDIR=/path/to/kernel/build ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-
```

This produces `bmp280.ko`.

> Do not enable the in-tree `CONFIG_BMP280` driver on the same kernel, since both would try to claim the device. The module need to be renamed `my_bmp280` to avoid clashing with the in-tree `bmp280`.

## Load and bind

Copy the module to the Pi and load it:

```
insmod my_bmp280.ko
```

Until the Device Tree overlay is added, bind the device manually:

```
echo my-bmp280 0x76 > /sys/bus/i2c/devices/i2c-1/new_device
```

Check the kernel log:

```
dmesg | tail
```

To unbind:

```
echo 0x76 > /sys/bus/i2c/devices/i2c-1/delete_device
rmmod my_bmp280
```

## Reading values & logs
```bash 
# echo my-bmp280 0x76 > /sys/bus/i2c/devices/i2c-1/new_device
[ 1888.349201] i2c i2c-1: new_device: Instantiated device my-bmp280 at 0x76
# insmod bmp280.ko 
[ 1893.287504] bmp280_driver: Chip id: 0x58 is valid
[ 1893.295150] bmp280_driver: Reset status sucessfull
[ 1893.295461] bmp280_driver: Configured the standby time and iir coefficient sucessfully
[ 1893.308512] bmp280_driver: Configured the control register sucessfully
[ 1894.339412] bmp280_driver:Press raw data read: 419719
[ 1894.344499] bmp280_driver:Temp raw data read: 510976
[ 1894.349511] bmp280_driver:curr_temp : 20.76 in Celcius
[ 1894.354673] bmp280_driver:curr_pressure: 992.6628 in hpa
[ 1894.360028] bmp280_driver:Driver initialized sucessfully
# cat /sys/bus/i2c/devices/1-0076/temperature 
20.90
# cat /sys/bus/i2c/devices/1-0076/pressure 
992.7506
# cat /sys/bus/i2c/devices/1-0076/temperature 
25.50
# cat /sys/bus/i2c/devices/1-0076/pressure 
993.2858
# cat /sys/bus/i2c/devices/1-0076/temperature 
23.90
# cat /sys/bus/i2c/devices/1-0076/pressure 
992.14937
# echo 0x76 > /sys/bus/i2c/devices/i2c-1/delete_device
[ 1958.968888] i2c i2c-1: delete_device: Deleting device my-bmp280 at 0x76
[ 1958.978996] Calling the bmp280 driver remove sucessful
```

## Driver details

- I2C device ID: `my-bmp280`
- Device Tree compatible: `custom,my-bmp280`
- Registered with `module_i2c_driver`
- Per-device state allocated with `devm_kzalloc` and attached with `i2c_set_clientdata`
- sysfs attributes defined with `DEVICE_ATTR_RO` and grouped through `dev_groups`

## References

- Bosch BMP280 datasheet
- Linux kernel I2C documentation (`Documentation/i2c/`)

## License

GPL-2.0 (required for kernel modules)