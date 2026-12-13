# clang-format off
SRC += mouse_2_movement.c
#Bootloader selection
BOOTLOADER = rp2040
# enable debugging
# CONSOLE_ENABLE = yes
# KEYCODE_STRING_ENABLE = yes

POINTING_DEVICE_ENABLE = yes 
POINTING_DEVICE_DRIVER = analog_joystick

OLED_ENABLE = yes 
OLED_DRIVER = ssd1306 
#OPT_DEFS += -DHAL_USE_I2C=TRUE
#OLED_TRANSPORT = i2c
I2C_DRIVER = vendor

RGBLIGHT_ENABLE = yes
WS2812_DRIVER = vendor

# clang-format on