//vcc P9_3
//gnd P9_1
//scl P9_19 
//sda P9_20

#include "stdio.h"
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_BUS_PATH "/dev/i2c-2"
#define SLAVE_ADDR 0x68

#define RAD_TO_DEG 57.29577951308232

int init_mpu(int file){
    uint8_t tx_buf[2];
    //seleciona dispositivo i2c
    if (ioctl(file, I2C_SLAVE, SLAVE_ADDR) < 0) {
        perror("Falha ao definir o endereco do escravo");
        return EXIT_FAILURE;
    }
    
    tx_buf[0] = 0x6B; /* PWR_MGMT_1 */
    tx_buf[1] = 0x01; /* Enable */
    if (write(file, tx_buf, 2) != 2) {
        perror("Erro ao gravar configuracao");
        return EXIT_FAILURE;
    } else {
        printf("Registrador gravado\n");
    }
    usleep(100000);
    
    printf("MPU inicializado\n");

    return EXIT_SUCCESS;
}

int main(void){
    int file;
    
    uint8_t accel_data[6];
    uint8_t reg_addr = 0x3B;
    
    int16_t ax;
    int16_t ay;
    int16_t az;
    
    double roll;
    double pitch;
    
    file = open(I2C_BUS_PATH, O_RDWR);
    
    if (file < 0) {
        perror("Erro ao abrir barramento I2C");
        return EXIT_FAILURE;
    }

    if (init_mpu(file) != EXIT_SUCCESS) {
        close(file);
        return EXIT_FAILURE;
    }

    while (1){
        reg_addr = 0x3B;

        if (write(file, &reg_addr, 1) != 1) {
            perror("Erro ao selecionar registrador");
        }
        
        if (read(file, accel_data, 6) != 6) {
            perror("Erro ao ler acelerometro");
            break;
        }
        
        ax = (int16_t)(
            ((uint16_t)accel_data[0] << 8) |
             accel_data[1]
        );

        ay = (int16_t)(
            ((uint16_t)accel_data[2] << 8) |
             accel_data[3]
        );

        az = (int16_t)(
            ((uint16_t)accel_data[4] << 8) |
             accel_data[5]
        );

        /*
         * Calcula inclinacao usando gravidade
         */
        roll =
            atan2((double)ay, (double)az)
            * RAD_TO_DEG;

        pitch =
            atan2(
                -(double)ax,
                sqrt(
                    (double)ay * ay +
                    (double)az * az
                )
            )
            * RAD_TO_DEG;

        printf("%.2f %.2f\n", roll, pitch);
        fflush(stdout);

        usleep(20000);
    }
    
    close(file);

    return EXIT_SUCCESS;
}
