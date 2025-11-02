#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include <time.h>


#define GPIO_ROW1 32
#define GPIO_ROW2 33
#define GPIO_ROW3 25
#define GPIO_ROW4 26
#define GPIO_ROW5 27
#define GPIO_ROW6 14
#define GPIO_ROW7 12
#define GPIO_ROW8 13


#define GPIO_COL1 23
#define GPIO_COL2 22
#define GPIO_COL3 19
#define GPIO_COL4 18
#define GPIO_COL5 15
#define GPIO_COL6 17
#define GPIO_COL7 16
#define GPIO_COL8 4

#define GPIO_BUTTON_1 2
#define GPIO_BUTTON_2 0

void init_hw(void)
{
    gpio_config_t io_conf;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.pull_down_en = 0;
    io_conf.pull_up_en = 0;
    
    io_conf.pin_bit_mask = (1ULL << GPIO_ROW1) |(1ULL << GPIO_ROW2) |(1ULL << GPIO_ROW3) |(1ULL << GPIO_ROW4) |(1ULL << GPIO_ROW5)
    |(1ULL << GPIO_ROW6) |(1ULL << GPIO_ROW7) | (1ULL << GPIO_ROW8) |(1ULL << GPIO_COL1) |(1ULL << GPIO_COL2)  |(1ULL << GPIO_COL3) 
    |(1ULL << GPIO_COL4)|(1ULL << GPIO_COL5) |(1ULL << GPIO_COL6)|(1ULL << GPIO_COL7) |(1ULL << GPIO_COL8)  ;
    gpio_config(&io_conf);

    gpio_config_t io_conf2;
    io_conf2.mode = GPIO_MODE_INPUT;
    io_conf2.pin_bit_mask = (1ULL << GPIO_BUTTON_1)|(1ULL << GPIO_BUTTON_2);
    io_conf2.intr_type = GPIO_INTR_DISABLE;
    io_conf2.pull_down_en = 0;
    io_conf2.pull_up_en = 1;
    gpio_config(&io_conf2);    
};
int der=0;
int izq=0;
int counter = 0;
int counter2 = 0;
int counter3 = 0;
int counter4=0;
int todascero =0;
int filas[64];
int columnas[64];
int bajar=1;
int acabo=0;
int digitSegments[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},  // 0
    {0, 0, 0, 0, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};

int sign1[8][8] = {
    {0, 0, 0, 1, 1, 0, 0, 0},  // 0
    {0, 0, 0, 0, 1, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};
int sign2[8][8] = {
    {0, 0, 1, 1, 1, 0, 0, 0},  // 0
    {0, 0, 0, 1, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};

int sign3[8][8] = {
    {0, 0, 0, 1, 1, 0, 0, 0},  // 0
    {0, 0, 0, 1, 1, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};

int sign4[8][8] = {
    {0, 0, 0, 1, 0, 0, 0, 0},  // 0
    {0, 0, 0, 1, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};
int sign5[8][8] = {
    {0, 0, 0, 1, 0, 0, 0, 0},  // 0
    {0, 0, 0, 0, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};
int aleatorio=0;
int suma[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},  // 0
    {0, 0, 0, 0, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};
int sumando[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},  // 0
    {0, 0, 0, 0, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};
int sumando2[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},  // 0
    {0, 0, 0, 0, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};
int sumando3[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},  // 0
    {0, 0, 0, 0, 0, 0, 0, 0},  // 1
    {0, 0, 0, 0, 0, 0, 0, 0},  // 2
    {0, 0, 0, 0, 0, 0, 0, 0},  // 3
    {0, 0, 0, 0, 0, 0, 0, 0},  // 4
    {0, 0, 0, 0, 0, 0, 0, 0},  // 5
    {0, 0, 0, 0, 0, 0, 0, 0},  // 6
    {0, 0, 0, 0, 0, 0, 0, 0},  // 7
};
int ganador[8][8] = {
    {1, 1, 1, 1, 1, 1, 1, 1},  // 0
    {1, 0, 0, 0, 0, 0, 0, 0},  // 1
    {1, 0, 0, 0, 0, 0, 0, 0},  // 2
    {1, 1, 1, 1, 1, 1, 1, 1},  // 3
    {1, 0, 0, 0, 0, 0, 0, 1},  // 4
    {1, 0, 0, 0, 0, 0, 0, 1},  // 5
    {1, 0, 0, 0, 0, 0, 0, 1},  // 6
    {1, 1, 1, 1, 1, 1, 1, 1},  // 7
};

int perdedor[8][8] = {
    {1, 1, 1, 1, 1, 1, 1, 1},  // 0
    {1, 0, 0, 0, 0, 0, 0, 1},  // 1
    {1, 0, 0, 0, 0, 0, 0, 1},  // 2
    {1, 1, 1, 1, 1, 1, 1, 1},  // 3
    {1, 0, 0, 0, 0, 0, 0, 0},  // 4
    {1, 0, 0, 0, 0, 0, 0, 0},  // 5
    {1, 0, 0, 0, 0, 0, 0, 0},  // 6
    {1, 0, 0, 0, 0, 0, 0, 0},  // 7
};
static bool x = 0;
static bool y = 0;
int counter7=0;
int win=0;
int loss=0;
void app_main()
{
    init_hw();
        while (1)
    {
        if (todascero==1){
            struct timespec tiempo;
            clock_gettime(CLOCK_REALTIME, &tiempo);
            srand(tiempo.tv_nsec);
            aleatorio=rand() % 5;
            switch(aleatorio) {
                case 0:
                    for(int i = 0; i < 8; i++) {
                        for(int j = 0; j < 8; j++) {
                            sumando[i][j]= sign1[i][j];
                            suma[i][j] = digitSegments[i][j] + sign1[i][j];
                        }
                    }
                    break;
                case 1:
                    for(int i = 0; i < 8; i++) {
                        for(int j = 0; j < 8; j++) {
                            sumando[i][j]= sign2[i][j];
                            suma[i][j] = digitSegments[i][j] + sign2[i][j];
                        }
                    }
                    break;
                case 2:
                    for(int i = 0; i < 8; i++) {
                        for(int j = 0; j < 8; j++) {
                            sumando[i][j]= sign3[i][j];
                            suma[i][j] = digitSegments[i][j] + sign3[i][j];
                        }
                    }
                    break;
                case 3:
                    for(int i = 0; i < 8; i++) {
                        for(int j = 0; j < 8; j++) {
                            sumando[i][j]= sign4[i][j];
                            suma[i][j] = digitSegments[i][j] + sign4[i][j];
                        }
                    }
                    break;  
                case 4:
                    for(int i = 0; i < 8; i++) {
                        for(int j = 0; j < 8; j++) {
                            sumando[i][j]= sign5[i][j];
                            suma[i][j] = digitSegments[i][j] + sign5[i][j];
                        }
                    }
                    break;                                                  
                default:
                    printf("Opción no válida.\n");
                    break;
            }
            for(int i = 0; i < 8; i++) {
                for(int j = 0; j < 8; j++) {
                    digitSegments[i][j] = suma[i][j];
                }
            }
        }
        todascero =1;
        for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(digitSegments[i][j] != 0) {
                todascero = 0; // Si encontramos un elemento que no es cero, cambiamos el valor de todasCero
                break; // No es necesario seguir recorriendo la matriz
            }
        }
        }
        switch(counter) {
            case 0:
                gpio_set_level(GPIO_COL1, 1);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 0);
                break;
            case 1:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 1);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 0);
                break;
            case 2:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 1);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 0);
                break;     
            case 3:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 1);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 0);
                break;
            case 4:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 1);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 0);
                break;           
            case 5:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 1);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 0);
                break;
            case 6:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 1);
                gpio_set_level(GPIO_COL8, 0);
                break;
            case 7:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 1);
                break;                                               
            default:
                gpio_set_level(GPIO_COL1, 0);
                gpio_set_level(GPIO_COL2, 0);
                gpio_set_level(GPIO_COL3, 0);
                gpio_set_level(GPIO_COL4, 0);
                gpio_set_level(GPIO_COL5, 0);
                gpio_set_level(GPIO_COL6, 0);
                gpio_set_level(GPIO_COL7, 0);
                gpio_set_level(GPIO_COL8, 0);
                break;
    }
        gpio_set_level(GPIO_ROW1,digitSegments[0][counter]);
        gpio_set_level(GPIO_ROW2,digitSegments[1][counter]);
        gpio_set_level(GPIO_ROW3,digitSegments[2][counter]);
        gpio_set_level(GPIO_ROW4,digitSegments[3][counter]);
        gpio_set_level(GPIO_ROW5,digitSegments[4][counter]);
        gpio_set_level(GPIO_ROW6,digitSegments[5][counter]);
        gpio_set_level(GPIO_ROW7,digitSegments[6][counter]);
        gpio_set_level(GPIO_ROW8,digitSegments[7][counter]);
        counter=counter+1;
        counter2=counter2+1;
        counter4=counter4+1;
        if(counter>7){
            counter=0;
        }
        if(counter4>17){
            counter4=0;
            bajar=1;
            der=1;
            izq=1;
            counter3=0;            
            x=gpio_get_level(GPIO_BUTTON_1);
            y=gpio_get_level(GPIO_BUTTON_2);        
            if(!x || !y){
            for(int i=0;i<64;i++){
                filas[i]=9;
                columnas[i]=9;
            }    
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    if (sumando[i][j] != 0) {
                        filas[counter3] = i;
                        columnas[counter3] = j;
                        counter3++;
                    }
                }
            }
                for(int i=0;i<64;i++){
                    if(columnas[i]==7){
                        der=0;
                    }
                    if(columnas[i]==0){
                        izq=0;
                    }    
                }             
            for(int i=0;i<64;i++){
                if(filas[i]==7){
                    bajar=0;
                }    
            }     
            if(bajar==1){              
            for(int i = 0; i < 8; i++) {
                for(int j = 0; j < 8; j++) {
                    digitSegments[i][j] =digitSegments[i][j]-sumando[i][j];
                    sumando2[i][j]=0;
                    suma[i][j]=0;
                }
            }             
                if(der==1)  {
                    for (int i = 0; i < 64; i++) {    
                        if(digitSegments[filas[i]][columnas[i]+1]==1){
                            der=0;
                        }                         
                    }
                }
                if(izq==1)  {
                    for (int i = 0; i < 64; i++) {    
                        if(digitSegments[filas[i]][columnas[i]-1]==1){
                            izq=0;
                        }                         
                    }
                }
                if(!x){
                if(der==1){
                    for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 7; j++) {
                            sumando2[i][j+1]=sumando[i][j];
                        }
                    }
                    for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando[i][j]=sumando2[i][j];
                            sumando2[i][j]=0;
                        }
                    }
                }
                }
                if(!y){
                if(izq==1){
                    for (int i = 0; i < 8; i++) {
                        for (int j = 1; j < 8; j++) {
                            sumando2[i][j-1]=sumando[i][j];
                        }
                    }
                    for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando[i][j]=sumando2[i][j];
                            sumando2[i][j]=0;
                        }
                    }
                }
                }               
                for (int i = 0; i < 7; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando2[i][j]=sumando[i][j];
                        }
                    } 
                for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando[i][j]=sumando2[i][j];
                            digitSegments[i][j]=digitSegments[i][j]+sumando[i][j];
                        }
                    }                     
            }
            }
        }
        if(counter2>100){
            counter2=0;
            for(int i = 0; i < 8; i++) {
                for(int j = 0; j < 8; j++) {
                    digitSegments[i][j] =digitSegments[i][j]-sumando[i][j];
                    sumando2[i][j]=0;
                    suma[i][j]=0;
                }
            }
            bajar=1;
            der=1;
            izq=1;
            counter3=0;
            for(int i=0;i<64;i++){
                filas[i]=9;
                columnas[i]=9;
            }
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    if (sumando[i][j] != 0) {
                        filas[counter3] = i;
                        columnas[counter3] = j;
                        counter3++;
                    }
                }
            } 
            for(int i=0;i<64;i++){
                if(filas[i]==7){
                    bajar=0;
                }
            } 
            if(bajar==1)  {
                for (int i = 0; i < 64; i++) {    
                    if(digitSegments[filas[i]+1][columnas[i]]==1){
                        bajar=0;
                    }                         
                }
            }
            if(bajar==1){
                for(int i=0;i<64;i++){
                    if(columnas[i]==7){
                        der=0;
                    }
                    if(columnas[i]==0){
                        izq=0;
                    }    
                }                 
                if(der==1)  {
                    for (int i = 0; i < 64; i++) {    
                        if(digitSegments[filas[i]+1][columnas[i]+1]==1){
                            der=0;
                        }                         
                    }
                }
                if(izq==1)  {
                    for (int i = 0; i < 64; i++) {    
                        if(digitSegments[filas[i]+1][columnas[i]-1]==1){
                            izq=0;
                        }                         
                    }
                }             
                x=gpio_get_level(GPIO_BUTTON_1);
                y=gpio_get_level(GPIO_BUTTON_2);                
                if(!x){
                if(der==1){
                    for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 7; j++) {
                            sumando2[i][j+1]=sumando[i][j];
                        }
                    }
                    for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando[i][j]=sumando2[i][j];
                            sumando2[i][j]=0;
                        }
                    }
                }
                }
                if(!y){
                if(izq==1){
                    for (int i = 0; i < 8; i++) {
                        for (int j = 1; j < 8; j++) {
                            sumando2[i][j-1]=sumando[i][j];
                        }
                    }
                    for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando[i][j]=sumando2[i][j];
                            sumando2[i][j]=0;
                        }
                    }
                }
                }               
                for (int i = 0; i < 7; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando2[i+1][j]=sumando[i][j];
                        }
                    } 
                for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 8; j++) {
                            sumando[i][j]=sumando2[i][j];
                            digitSegments[i][j]=digitSegments[i][j]+sumando[i][j];
                        }
                    }                     
            }
            if(bajar==0){
                int counter5=0;
                int feli=0;
                for (int i = 0; i < 8; i++) {
                        for (int j = 0; j < 8; j++) {
                            digitSegments[i][j]=digitSegments[i][j]+sumando[i][j];
                            sumando[i][j]=0;
                            sumando2[i][j]=0;
                        }
                    } 
                for (int i = 0; i < 8; i++) {
                    counter5=0;
                        for (int j = 0; j < 8; j++) {
                            if(digitSegments[i][j]==1){
                                counter5++;
                            }
                        }
                    if(counter5==8){
                        feli=i;
                        counter7=counter7+8;
                    }
                    } 
                if(feli!=0){
                    for(int i=0;i<8;i++){
                        digitSegments[0][i]=0;
                    }
                    for(int i=feli;i>=1;i--){
                        for(int j=0;j<8;j++){
                            digitSegments[i][j]=digitSegments[i-1][j];
                        }
                    }
                }               
                todascero=1;  
                counter3=0;
                for(int i=0;i<64;i++){
                    filas[i]=9;
                    columnas[i]=9;
                }
                for (int i = 0; i < 8; i++) {
                    for (int j = 0; j < 8; j++) {
                        if (digitSegments[i][j] != 0) {
                            filas[counter3] = i;
                            columnas[counter3] = j;
                            counter3++;
                        }
                    }
                }             
                for(int i=0;i<64;i++){
                    if(filas[i]==0){
                        acabo=1;
                    }
                }
                if(acabo==1){
                for (int i = 0; i < 8; i++) {
                    for (int j = 0; j < 8; j++) {
                        if (digitSegments[i][j] != 0) {
                            counter7++;
                        }
                    }
                }                    
                }
                if(counter7>20){
                    win=1;
                    loss=0;
                }if(counter7<20){
                    win=0;
                    loss=1;
                }
                if(acabo==1){
                if(win==1){
                    for(int i=0;i<8;i++){
                        for(int j=0;j<8;j++){
                            digitSegments[i][j]=ganador[i][j];
                            todascero=0;
                        }
                    }
                }  
                if(loss==1){
                    for(int i=0;i<8;i++){
                        for(int j=0;j<8;j++){
                            digitSegments[i][j]=perdedor[i][j];
                            todascero=0;
                        }
                    }
                }   
                }                            
            }
        }       

        vTaskDelay(10 / portTICK_PERIOD_MS);              
    }
}