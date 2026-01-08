
#ifndef _GLOBAL_H
#define _GLOBAL_H


//Common    
typedef union 
{
	unsigned int int_value;
    int signed_value;
	struct{
		uint8_t byteL;//lsb
		uint8_t byteH;//msb
    };
}uint16_type;

typedef union long_float_ref
{
	float float_var;
	unsigned long long_var;
	struct{
        uint16_t word1; //lsb
        uint16_t word2; //msb
    };
    
    struct{
        int int1;
        int int2;
    };
    
    struct{
		uint8_t byte1;//LSB
		uint8_t byte2;
		uint8_t byte3;
		uint8_t byte4;//MSB
	};
    
	
}type_float_n_long;

//UART Related Parameters
 typedef enum{
    RX_IDEAL=0,
    RX_BYTE1_REC,
    RX_WAIT,
    RX_COMPLETE,
    RX_OVERFLOW,
    RX_TIMEOUT
}rxbuff_sta;    

typedef struct
{
    uint8_t buff[64];
    uint8_t buff_len;
    uint8_t process_buff;
}buffer_t;

typedef struct
{
    uint8_t tx_buff[256];
    uint8_t rx_buff[256];
    volatile uint8_t txbufflen;
    volatile uint8_t txdone;
    volatile uint8_t rxbufflen;
    volatile rxbuff_sta rxstatus;
    volatile uint16_t rx_overflow;
    volatile uint8_t rx_overflow_flag;
}uart_params;




//END of uart Related parameters   



#endif