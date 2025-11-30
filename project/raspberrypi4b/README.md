### 1. Board

#### 1.1 Board Info

Board Name: Raspberry Pi 4B.

IIC Pin: SCL/SDA GPIO3/GPIO2.

### 2. Install

#### 2.1 Dependencies

Install the necessary dependencies.

```shell
sudo apt-get install libgpiod-dev pkg-config cmake -y
```

#### 2.2 Makefile

Build the project.

```shell
make
```

Install the project and this is optional.

```shell
sudo make install
```

Uninstall the project and this is optional.

```shell
sudo make uninstall
```

#### 2.3 CMake

Build the project.

```shell
mkdir build && cd build 
cmake .. 
make
```

Install the project and this is optional.

```shell
sudo make install
```

Uninstall the project and this is optional.

```shell
sudo make uninstall
```

Test the project and this is optional.

```shell
make test
```

Find the compiled library in CMake. 

```cmake
find_package(hdc302x REQUIRED)
```

### 3. HDC302X

#### 3.1 Command Instruction

1. Show hdc302x chip and driver information.

   ```shell
   hdc302x (-i | --information)
   ```

2. Show hdc302x help.

   ```shell
   hdc302x (-h | --help)
   ```

3. Show hdc302x pin connections of the current board.

   ```shell
   hdc302x (-p | --port)
   ```

4. Run hdc302x register test

   ```shell
   hdc302x (-t reg | --test=reg) [--addr=<0 | 1 | 2 | 3>]
   ```
   
5. Run hdc302x read test, num is test times.

   ```shell
   hdc302x (-t read | --test=read) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]
   ```
   
6. Run hdc302x interrupt test, deg is the temperature threshold, percent is the humidity percent threshold, num means test times.

   ```shell
   hdc302x (-t int | --test=int) [--addr=<0 | 1 | 2 | 3>] [--temperature-high=<deg>] [--temperature-low=<deg>] [--humidity-high=<percent>] [--humidity-low=<percent>] [--times=<num>]
   ```
   
7. Run hdc302x read function, num is read times.

   ```shell
   hdc302x (-e read | --example=read) [--addr=<0 | 1 | 2>] [--times=<num>]
   ```

8. Run hdc302x shot function, num is read times.

   ```shell
   hdc302x (-e shot | --example=shot) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]
   ```
   
9. Run hdc302x id function.

   ```shell
   hdc302x (-e id | --example=id) [--addr=<0 | 1 | 2 | 3>]
   ```
   
10. Run hdc302x reset function.

       ```shell
       hdc302x (-e reset | --example=reset) [--addr=<0 | 1 | 2 | 3>]
       ```

11. Run hdc302x interrupt function, deg is the temperature threshold, percent is the humidity percent threshold, num means test times.

       ```shell
       hdc302x (-e int | --example=int) [--addr=<0 | 1 | 2 | 3>] [--temperature-high=<deg>] [--temperature-low=<deg>] [--humidity-high=<percent>] [--humidity-low=<percent>] [--times=<num>]
       ```
#### 3.2 Command Example

```shell
./hdc302x -i

hdc302x: chip is Texas Instruments HDC302X.
hdc302x: manufacturer is Texas Instruments.
hdc302x: interface is IIC.
hdc302x: driver version is 1.0.
hdc302x: min supply voltage is 1.6V.
hdc302x: max supply voltage is 5.5V.
hdc302x: max current is 0.17mA.
hdc302x: max temperature is 125.0C.
hdc302x: min temperature is -40.0C.
```

```shell
./hdc302x -p

hdc302x: SCL connected to GPIO3(BCM).
hdc302x: SDA connected to GPIO2(BCM).
```

```shell
./hdc302x -t reg --addr=0

hdc302x: chip is Texas Instruments HDC302X.
hdc302x: manufacturer is Texas Instruments.
hdc302x: interface is IIC.
hdc302x: driver version is 1.0.
hdc302x: min supply voltage is 1.6V.
hdc302x: max supply voltage is 5.5V.
hdc302x: max current is 0.17mA.
hdc302x: max temperature is 125.0C.
hdc302x: min temperature is -40.0C.
hdc302x: start register test.
hdc302x: hdc302x_set_addr/hdc302x_get_addr test.
hdc302x: set addr 00.
hdc302x: check addr ok.
hdc302x: set addr 01.
hdc302x: check addr ok.
hdc302x: set addr 10.
hdc302x: check addr ok.
hdc302x: set addr 11.
hdc302x: check addr ok.
hdc302x: hdc302x_set_low_power_mode/hdc302x_get_low_power_mode test.
hdc302x: set low power mode0.
hdc302x: check low power mode ok.
hdc302x: set low power mode1.
hdc302x: check low power mode ok.
hdc302x: set low power mode2.
hdc302x: check low power mode ok.
hdc302x: set low power mode3.
hdc302x: check low power mode ok.
hdc302x: hdc302x_set_auto_mode/hdc302x_get_auto_mode test.
hdc302x: set auto mode 0.5hz.
hdc302x: check auto mode ok.
hdc302x: set auto mode 1hz.
hdc302x: check auto mode ok.
hdc302x: set auto mode 2hz.
hdc302x: check auto mode ok.
hdc302x: set auto mode 4hz.
hdc302x: check auto mode ok.
hdc302x: set auto mode 10hz.
hdc302x: check auto mode ok.
hdc302x: hdc302x_write_set_low_alert/hdc302x_read_set_low_alert test.
hdc302x: write threshold 0xB0F2.
hdc302x: check threshold ok.
hdc302x: hdc302x_write_clear_low_alert/hdc302x_read_clear_low_alert test.
hdc302x: write threshold 0x5641.
hdc302x: check threshold ok.
hdc302x: hdc302x_write_set_high_alert/hdc302x_read_set_high_alert test.
hdc302x: write threshold 0xFCA5.
hdc302x: check threshold ok.
hdc302x: hdc302x_write_clear_high_alert/hdc302x_read_clear_high_alert test.
hdc302x: write threshold 0xAEA6.
hdc302x: check threshold ok.
hdc302x: hdc302x_set_heater_power/hdc302x_get_heater_power test.
hdc302x: set heater power 0x2F1B.
hdc302x: check heater power ok.
hdc302x: hdc302x_enable_heater test.
hdc302x: check enable heater ok.
hdc302x: hdc302x_disable_heater test.
hdc302x: check disable heater ok.
hdc302x: hdc302x_get_nist_id test.
hdc302x: nist id is 0x3E 0x0D 0x73 0xA5 0x57 0xAA.
hdc302x: hdc302x_get_status test.
hdc302x: status is 0x8010.
hdc302x: hdc302x_clear_status test.
hdc302x: check clear status ok.
hdc302x: hdc302x_alert_threshold_convert_to_register/hdc302x_alert_threshold_convert_to_data test.
hdc302x: set temperature 83.35C.
hdc302x: set humidity 53.86%.
hdc302x: check temperature 83.18C.
hdc302x: check humidity 53.13%.
hdc302x: hdc302x_offset_convert_to_register/hdc302x_offset_convert_to_data test.
hdc302x: set temperature symbol 0.
hdc302x: set temperature 14.21C.
hdc302x: set humidity symbol 1.
hdc302x: set humidity 3.62%.
hdc302x: check temperature symbol 0.
hdc302x: check temperature 14.13C.
hdc302x: check humidity symbol 1.
hdc302x: check humidity 3.52%.
hdc302x: hdc302x_nvm_read_temperature_humidity_offset test.
hdc302x: nvm read temperature humidity offset is 0x0000.
hdc302x: hdc302x_nvm_program_temperature_humidity_offset test.
hdc302x: check nvm program temperature humidity offset ok.
hdc302x: hdc302x_nvm_read_config test.
hdc302x: nvm read config is 0x0000.
hdc302x: hdc302x_nvm_program_config test.
hdc302x: check nvm program config ok.
hdc302x: hdc302x_soft_reset test.
hdc302x: check soft reset ok.
hdc302x: hdc302x_nvm_program_alert_threshold test.
hdc302x: check nvm program alert threshold ok.
hdc302x: finish register test.
```

```shell
./hdc302x -t read --addr=0 --times=3

hdc302x: chip is Texas Instruments HDC302X.
hdc302x: manufacturer is Texas Instruments.
hdc302x: interface is IIC.
hdc302x: driver version is 1.0.
hdc302x: min supply voltage is 1.6V.
hdc302x: max supply voltage is 5.5V.
hdc302x: max current is 0.17mA.
hdc302x: max temperature is 125.0C.
hdc302x: min temperature is -40.0C.
hdc302x: start read test.
hdc302x: single read test.
hdc302x: set low power mode 0.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.30%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.29%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.33%.
hdc302x: set low power mode 1.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 21.36%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.37%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 21.38%.
hdc302x: set low power mode 2.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.50%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 21.55%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 21.68%.
hdc302x: set low power mode 3.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 21.81%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.89%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 21.98%.
hdc302x: continuous read test.
hdc302x: set low power mode 0.
hdc302x: set auto mode 0.5Hz.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.87%.
hdc302x: only humidity is 21.87%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.90C.
hdc302x: humidity min is 21.87%.
hdc302x: humidity max is 21.87%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.75%.
hdc302x: only humidity is 21.75%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.90C.
hdc302x: humidity min is 21.75%.
hdc302x: humidity max is 21.87%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.60%.
hdc302x: only humidity is 21.60%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.90C.
hdc302x: humidity min is 21.60%.
hdc302x: humidity max is 21.87%.
hdc302x: set auto mode 1Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.22%.
hdc302x: only humidity is 22.22%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.22%.
hdc302x: humidity max is 22.22%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.15%.
hdc302x: only humidity is 22.15%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.15%.
hdc302x: humidity max is 22.22%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 22.17%.
hdc302x: only humidity is 22.17%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.15%.
hdc302x: humidity max is 22.22%.
hdc302x: set auto mode 2Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.50%.
hdc302x: only humidity is 22.50%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.50%.
hdc302x: humidity max is 22.58%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 22.65%.
hdc302x: only humidity is 22.65%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.50%.
hdc302x: humidity max is 22.65%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 22.56%.
hdc302x: only humidity is 22.53%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.50%.
hdc302x: humidity max is 22.65%.
hdc302x: set auto mode 4Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.57%.
hdc302x: only humidity is 22.57%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.56%.
hdc302x: humidity max is 22.57%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.61%.
hdc302x: only humidity is 22.61%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.55%.
hdc302x: humidity max is 22.61%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.57%.
hdc302x: only humidity is 22.57%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.55%.
hdc302x: humidity max is 22.61%.
hdc302x: set auto mode 10Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.51%.
hdc302x: only humidity is 22.51%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.50%.
hdc302x: humidity max is 22.52%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.35%.
hdc302x: only humidity is 22.33%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.33%.
hdc302x: humidity max is 22.52%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.36%.
hdc302x: only humidity is 22.36%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.30%.
hdc302x: humidity max is 22.52%.
hdc302x: set low power mode 1.
hdc302x: set auto mode 0.5Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.26%.
hdc302x: only humidity is 22.26%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.26%.
hdc302x: humidity max is 22.26%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 21.90%.
hdc302x: only humidity is 21.90%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 21.90%.
hdc302x: humidity max is 22.26%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 21.80%.
hdc302x: only humidity is 21.80%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 21.80%.
hdc302x: humidity max is 22.26%.
hdc302x: set auto mode 1Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.31%.
hdc302x: only humidity is 22.31%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.31%.
hdc302x: humidity max is 22.31%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.36%.
hdc302x: only humidity is 22.36%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.31%.
hdc302x: humidity max is 22.36%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.51%.
hdc302x: only humidity is 22.51%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.31%.
hdc302x: humidity max is 22.51%.
hdc302x: set auto mode 2Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.61%.
hdc302x: only humidity is 22.61%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.60%.
hdc302x: humidity max is 22.61%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.58%.
hdc302x: only humidity is 22.58%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.57%.
hdc302x: humidity max is 22.61%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 22.53%.
hdc302x: only humidity is 22.51%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.51%.
hdc302x: humidity max is 22.61%.
hdc302x: set auto mode 4Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.33%.
hdc302x: only humidity is 22.33%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.28%.
hdc302x: humidity max is 22.39%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.21%.
hdc302x: only humidity is 22.21%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.19%.
hdc302x: humidity max is 22.39%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.19%.
hdc302x: only humidity is 22.18%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.18%.
hdc302x: humidity max is 22.39%.
hdc302x: set auto mode 10Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.35%.
hdc302x: only humidity is 22.35%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.28%.
hdc302x: humidity max is 22.40%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.66%.
hdc302x: only humidity is 22.66%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.28%.
hdc302x: humidity max is 22.67%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.71%.
hdc302x: only humidity is 22.71%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.28%.
hdc302x: humidity max is 22.72%.
hdc302x: set low power mode 2.
hdc302x: set auto mode 0.5Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.59%.
hdc302x: only humidity is 22.59%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.59%.
hdc302x: humidity max is 22.59%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.33%.
hdc302x: only humidity is 22.33%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.33%.
hdc302x: humidity max is 22.59%.
hdc302x: temperature is 26.97C.
hdc302x: humidity is 22.00%.
hdc302x: only humidity is 22.00%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.00%.
hdc302x: humidity max is 22.59%.
hdc302x: set auto mode 1Hz.
hdc302x: temperature is 26.97C.
hdc302x: humidity is 22.71%.
hdc302x: only humidity is 22.71%.
hdc302x: temperature min is 26.97C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.71%.
hdc302x: humidity max is 22.71%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.71%.
hdc302x: only humidity is 22.71%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.71%.
hdc302x: humidity max is 22.71%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.69%.
hdc302x: only humidity is 22.69%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.69%.
hdc302x: humidity max is 22.71%.
hdc302x: set auto mode 2Hz.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 22.73%.
hdc302x: only humidity is 22.73%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.73%.
hdc302x: humidity max is 22.77%.
hdc302x: temperature is 26.97C.
hdc302x: humidity is 22.77%.
hdc302x: only humidity is 22.77%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.73%.
hdc302x: humidity max is 22.77%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 22.72%.
hdc302x: only humidity is 22.70%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.70%.
hdc302x: humidity max is 22.77%.
hdc302x: set auto mode 4Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.65%.
hdc302x: only humidity is 22.65%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.65%.
hdc302x: humidity max is 22.67%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.64%.
hdc302x: only humidity is 22.64%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.62%.
hdc302x: humidity max is 22.67%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.59%.
hdc302x: only humidity is 22.59%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.57%.
hdc302x: humidity max is 22.67%.
hdc302x: set auto mode 10Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.68%.
hdc302x: only humidity is 22.68%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.67%.
hdc302x: humidity max is 22.71%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.52%.
hdc302x: only humidity is 22.52%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.52%.
hdc302x: humidity max is 22.71%.
hdc302x: temperature is 26.97C.
hdc302x: humidity is 22.41%.
hdc302x: only humidity is 22.41%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.41%.
hdc302x: humidity max is 22.71%.
hdc302x: set low power mode 3.
hdc302x: set auto mode 0.5Hz.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.34%.
hdc302x: only humidity is 22.34%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.92C.
hdc302x: humidity min is 22.34%.
hdc302x: humidity max is 22.34%.
hdc302x: temperature is 26.99C.
hdc302x: humidity is 22.38%.
hdc302x: only humidity is 22.38%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.34%.
hdc302x: humidity max is 22.38%.
hdc302x: temperature is 26.86C.
hdc302x: humidity is 22.29%.
hdc302x: only humidity is 22.29%.
hdc302x: temperature min is 26.86C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.29%.
hdc302x: humidity max is 22.38%.
hdc302x: set auto mode 1Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.03%.
hdc302x: only humidity is 22.03%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.03%.
hdc302x: humidity max is 22.03%.
hdc302x: temperature is 26.97C.
hdc302x: humidity is 22.07%.
hdc302x: only humidity is 22.07%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.03%.
hdc302x: humidity max is 22.07%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.03%.
hdc302x: only humidity is 22.03%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.97C.
hdc302x: humidity min is 22.03%.
hdc302x: humidity max is 22.07%.
hdc302x: set auto mode 2Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.08%.
hdc302x: only humidity is 22.08%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.08%.
hdc302x: humidity max is 22.08%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 22.04%.
hdc302x: only humidity is 22.04%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.01%.
hdc302x: humidity max is 22.08%.
hdc302x: temperature is 26.90C.
hdc302x: humidity is 21.99%.
hdc302x: only humidity is 21.97%.
hdc302x: temperature min is 26.90C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 21.97%.
hdc302x: humidity max is 22.08%.
hdc302x: set auto mode 4Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.19%.
hdc302x: only humidity is 22.19%.
hdc302x: temperature min is 26.94C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.13%.
hdc302x: humidity max is 22.23%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.33%.
hdc302x: only humidity is 22.33%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.94C.
hdc302x: humidity min is 22.13%.
hdc302x: humidity max is 22.35%.
hdc302x: temperature is 26.92C.
hdc302x: humidity is 22.26%.
hdc302x: only humidity is 22.26%.
hdc302x: temperature min is 26.92C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.13%.
hdc302x: humidity max is 22.35%.
hdc302x: set auto mode 10Hz.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.13%.
hdc302x: only humidity is 22.13%.
hdc302x: temperature min is 26.88C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.13%.
hdc302x: humidity max is 22.16%.
hdc302x: temperature is 26.94C.
hdc302x: humidity is 22.08%.
hdc302x: only humidity is 22.08%.
hdc302x: temperature min is 26.88C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.08%.
hdc302x: humidity max is 22.16%.
hdc302x: temperature is 26.88C.
hdc302x: humidity is 22.03%.
hdc302x: only humidity is 22.03%.
hdc302x: temperature min is 26.88C.
hdc302x: temperature max is 26.99C.
hdc302x: humidity min is 22.03%.
hdc302x: humidity max is 22.16%.
hdc302x: finish read test
```

```shell
./hdc302x -t int --addr=0 --temperature-high=30 --temperature-low=25 --humidity-high=30 --humidity-low=25 --times=3

hdc302x: chip is Texas Instruments HDC302X.
hdc302x: manufacturer is Texas Instruments.
hdc302x: interface is IIC.
hdc302x: driver version is 1.0.
hdc302x: min supply voltage is 1.6V.
hdc302x: max supply voltage is 5.5V.
hdc302x: max current is 0.17mA.
hdc302x: max temperature is 125.0C.
hdc302x: min temperature is -40.0C.
hdc302x: start interrupt test.
hdc302x: temperature is 29.28C.
hdc302x: humidity is 20.60%.
hdc302x: irq overall alert.
hdc302x: irq rh tracking alert.
hdc302x: irq rh low tracking alert.
hdc302x: temperature is 29.32C.
hdc302x: humidity is 20.62%.
hdc302x: irq overall alert.
hdc302x: irq rh tracking alert.
hdc302x: irq rh low tracking alert.
hdc302x: temperature is 29.30C.
hdc302x: humidity is 20.69%.
hdc302x: irq overall alert.
hdc302x: irq rh tracking alert.
hdc302x: irq rh low tracking alert.
hdc302x: finish interrupt test.
```

```shell
./hdc302x -e read --addr=0 --times=3

hdc302x: 1/3.
hdc302x: temperature is 29.28C.
hdc302x: humidity is 20.63%.
hdc302x: humidity min is 20.63%.
hdc302x: humidity max is 20.66%.
hdc302x: temperature min is 29.26C.
hdc302x: temperature max is 29.30C.
hdc302x: 2/3.
hdc302x: temperature is 29.28C.
hdc302x: humidity is 20.58%.
hdc302x: humidity min is 20.58%.
hdc302x: humidity max is 20.66%.
hdc302x: temperature min is 29.26C.
hdc302x: temperature max is 29.30C.
hdc302x: 3/3.
hdc302x: temperature is 29.28C.
hdc302x: humidity is 20.51%.
hdc302x: humidity min is 20.51%.
hdc302x: humidity max is 20.66%.
hdc302x: temperature min is 29.26C.
hdc302x: temperature max is 29.30C
```

```shell
./hdc302x -e shot --addr=0 --times=3

hdc302x: 1/3.
hdc302x: temperature is 29.26C.
hdc302x: humidity is 20.70%.
hdc302x: 2/3.
hdc302x: temperature is 29.26C.
hdc302x: humidity is 20.80%.
hdc302x: 3/3.
hdc302x: temperature is 29.26C.
hdc302x: humidity is 20.77%.
```

```shell
./hdc302x -e id --addr=0

hdc302x: nist id is 0x3E 0x0D 0x73 0xA5 0x57 0xAA.
```

```shell
./hdc302x -e reset --addr=0

hdc302x: soft reset.
```

```shell
./hdc302x -e int --addr=0 --temperature-high=30 --temperature-low=25 --humidity-high=30 --humidity-low=25 --times=3

hdc302x: 1/3.
hdc302x: temperature is 29.26C.
hdc302x: humidity is 21.64%.
hdc302x: irq overall alert.
hdc302x: irq rh tracking alert.
hdc302x: irq rh low tracking alert.
hdc302x: 2/3.
hdc302x: temperature is 29.26C.
hdc302x: humidity is 21.54%.
hdc302x: irq overall alert.
hdc302x: irq rh tracking alert.
hdc302x: irq rh low tracking alert.
hdc302x: 3/3.
hdc302x: temperature is 29.26C.
hdc302x: humidity is 21.47%.
hdc302x: irq overall alert.
hdc302x: irq rh tracking alert.
hdc302x: irq rh low tracking alert.
```

```shell
./hdc302x -h

Usage:
  hdc302x (-i | --information)
  hdc302x (-h | --help)
  hdc302x (-p | --port)
  hdc302x (-t reg | --test=reg) [--addr=<0 | 1 | 2 | 3>]
  hdc302x (-t read | --test=read) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]
  hdc302x (-t int | --test=int) [--addr=<0 | 1 | 2 | 3>] [--temperature-high=<deg>]
          [--temperature-low=<deg>] [--humidity-high=<percent>] [--humidity-low=<percent>] [--times=<num>]
  hdc302x (-e read | --example=read) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]
  hdc302x (-e shot | --example=shot) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]
  hdc302x (-e id | --example=id) [--addr=<0 | 1 | 2 | 3>]
  hdc302x (-e reset | --example=reset) [--addr=<0 | 1 | 2 | 3>]
  hdc302x (-e int | --example=int) [--addr=<0 | 1 | 2 | 3>] [--temperature-high=<deg>]
          [--temperature-low=<deg>] [--humidity-high=<percent>] [--humidity-low=<percent>] [--times=<num>]

Options:
      --addr=<0 | 1 | 2 | 3>
                        Set the addr.([default: 0])
  -e <read | shot | id | reset | int>, --example=<read | shot | id | reset | int>
                        Run the driver example.
  -h, --help            Show the help.
      --humidity-high=<percent>
                        Set the humidity high threshold.([default: 50.0])
      --humidity-low=<percent>
                        Set the humidity low threshold.([default: 30.0])
  -i, --information     Show the chip information.
  -p, --port            Display the pin connections of the current board.
  -t <reg | read | int>, --test=<reg | read | int>
                        Run the driver test.
      --temperature-high=<deg>
                        Set the temperature high threshold.([default: 30.0])
      --temperature-low=<deg>
                        Set the temperature low threshold.([default: 20.0])
      --times=<num>     Set the running times.([default: 3])
```
