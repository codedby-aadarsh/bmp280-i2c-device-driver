savedcmd_/mnt/data/bmp280-i2c-driver/bmp280.mod := printf '%s\n'   bmp280.o | awk '!x[$$0]++ { print("/mnt/data/bmp280-i2c-driver/"$$0) }' > /mnt/data/bmp280-i2c-driver/bmp280.mod
