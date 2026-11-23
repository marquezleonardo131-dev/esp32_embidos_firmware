
#include "esp_err.h"
#include "esp_log.h"
#include "gpio_2026.h"
#include "gpio_config_2026.h"
#include "include/gpio_2026.h"

//FUNCION: valid_pin(uint8_t num) num: validacion que contega el pin la placa de desarollo
static esp_err_t valid_pin(uint8_t num){
	const char* tag = "valid_pin";
	if(IS_GPIO(num)){
		return ESP_OK;
	}
	ESP_LOGE(tag, "Error: Gpio invalido");
	return ESP_ERR_INVALID_ARG;
}
//FUNCION: valid_pin(uint8_t num) num: validacion que contega para el manejo de salida de datos
static esp_err_t valid_gpio_out(uint8_t num){
	const char* tag = "valid_gpio_out";
	if(IS_GPIO(num)&&IS_ONLY_IN(num)){
		ESP_LOGE(tag, "Error: Gpio no puede ser salida");
		return ESP_ERR_INVALID_ARG;
	}
	return ESP_OK;
}
//FUNCION: valid_pin(uint8_t num) num: habiliatacion de la salida del pin de la placa de desarollo
esp_err_t gpio_output(uint8_t num){
	const char* tag = "gpio_output";
	if(valid_gpio_out(num) != ESP_OK){
		ESP_LOGE(tag, "Error: Gpio no se pudo configurar como salida");
		return ESP_ERR_INVALID_ARG;
	}
	*ptr_gpio_enable_w1ts = (_BIT(num));
	return ESP_OK;
}
//FUNCION: valid_pin(uint8_t num) num: habiliatacion de la entrada del pin de la placa de desarollo
esp_err_t gpio_entrada(uint8_t num, pull_type_e_t pull_type){
	const char* tag = "gpio_entrada";
	if(valid_pin(num) != ESP_OK){
		ESP_LOGE(tag, "Error: Gpio no se pudo configurar como entrada");
		return ESP_ERR_INVALID_ARG;
	}
	*ptr_gpio_enable_w1tc = _BIT(num); // para deshabilitar la salida
	IOMUX_REG(num) |= FUN_IE;
	IOMUX_REG(num) |= MCU_SEL;
	if(pull_type == PULLUP)
		IOMUX_REG(num) |= FUN_WPU;
	if(pull_type == PULLDOWN)
		IOMUX_REG(num) |= FUN_WPD;
	return ESP_OK;
}

//FUNCION: Escritura del pin correspondiente
esp_err_t gpio_write(uint8_t num, bool state){
	if(state){	*ptr_gpio_enable_w1ts |= (_BIT(num));
	}else{		*ptr_gpio_enable_w1tc |= (_BIT(num));} 	
	return ESP_OK;
}

//FUNCION: lectura del pin correspondiente
esp_err_t gpio_ready(uint8_t num ){
	if( ((*ptr_gpio_in)>>num) & 0x01 ) return true;
 	return false;
}
