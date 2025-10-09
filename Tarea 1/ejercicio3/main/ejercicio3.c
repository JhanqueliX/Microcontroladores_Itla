
/*la task sirven para ejecutar funciones en paralelo, sin que interfieran unas con otras.
Estas se utilizan usando freeRTOS ya que es el sistema operativo quien maneja cuando entra
o sale una tarea para que se cumpla en el tempo correcto.
*/

/*Las task solo se crean y empiezan a egecutarse no es algo que se instancie*/

#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#define ledR 33
#define ledG 25
#define ledB 26
#define STACK_SIZE 1024*2
#define R_delay 1000
#define G_delay 2000
#define B_delay 4000

const char *tag = "Main";

esp_err_t init_led(void);
esp_err_t create_tasks(void); //para crear una tarea se usa esta funcion 
void vTaskR(void *pvParameters); // esta funcion es la api que dice al sistema operativo que tarea realiza
void vTaskG(void *pvParameters); // creamos un metodo para cada tarea
void vTaskB(void *pvParameters);

void app_main(void) 
{
    init_led();
    create_tasks(); //el sistema operativo se encargara de que todo funciones correctamente
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(500));
        printf("hello from main \n");
    }
}
esp_err_t init_led()
{
    gpio_reset_pin(ledR);
    gpio_set_direction(ledR, GPIO_MODE_OUTPUT);
    gpio_reset_pin(ledG);
    gpio_set_direction(ledG, GPIO_MODE_OUTPUT);
    gpio_reset_pin(ledB);
    gpio_set_direction(ledB, GPIO_MODE_OUTPUT);
    return ESP_OK;
}

esp_err_t create_tasks(void) // con esta funcion creamos las tareas
{
    static uint8_t ucParameterToPass;
    TaskHandle_t xHandle = NULL;

    xTaskCreate(vTaskR,            //aqui iniciamos esas funcionalidades
                "vTaskR",
                STACK_SIZE,
                &ucParameterToPass,
                1,
                &xHandle);

    xTaskCreate(vTaskG,
                "vTaskG",
                STACK_SIZE,
                &ucParameterToPass,
                1,
                &xHandle);
    
    xTaskCreate(vTaskB,
                "vTaskB",
                STACK_SIZE,
                &ucParameterToPass,
                1,
                &xHandle);

    return ESP_OK;
}

void vTaskR(void *pvParameters) //aqui definimos la funcionalidad de cada tarea, en escencia es el app_main de cada tarea
{
    while (1)
    {
        ESP_LOGI(tag, "Led R");
        gpio_set_level(ledR, 1);
        vTaskDelay(pdMS_TO_TICKS(R_delay));
        gpio_set_level(ledR, 0);
        vTaskDelay(pdMS_TO_TICKS(R_delay));
    }
}

void vTaskG(void *pvParameters)
{
    while (1)
    {
        ESP_LOGW(tag, "Led G");
        gpio_set_level(ledG, 1);
        vTaskDelay(pdMS_TO_TICKS(G_delay));
        gpio_set_level(ledG, 0);
        vTaskDelay(pdMS_TO_TICKS(G_delay));
    }
}

void vTaskB(void *pvParameters)
{
    while (1)
    {
        ESP_LOGE(tag, "Led B");
        gpio_set_level(ledB, 1);
        vTaskDelay(pdMS_TO_TICKS(B_delay));
        gpio_set_level(ledB, 0);
        vTaskDelay(pdMS_TO_TICKS(B_delay));
    }
}