// Endereço dos registradores
#define SIM_SCGC5    (*(volatile unsigned int*)0x40048038) // Registrador de Clock
#define PORTB_PCR19  (*(volatile unsigned int*)0x4004A04C) // Pino 19 (Porta B)
#define GPIOB_PDDR   (*(volatile unsigned int*)0x400FF054) // Direção dos Pinos da Porta B
#define GPIOB_PSOR   (*(volatile unsigned int*)0x400FF044) // Set 
#define GPIOB_PCOR   (*(volatile unsigned int*)0x400FF048) // Clear 

void delayMs(int n); 

int main(void) {    
    // Habilitar clock da porta B            
    SIM_SCGC5 |= (1 << 10);     
    
    // Configurar Pino 19 como GPIO
    PORTB_PCR19 &= ~0x700;      
    PORTB_PCR19 |= 0x100;   
    
    // Setar a direção do Pino como Saída 
    GPIOB_PDDR |= (1 << 19); 
    
    // Loop infinito para piscar o LED
    for (; ; ) {                     
        // Habilitar saída (acende o LED verde)
        GPIOB_PCOR = (1 << 19); 
        
        // Função de espera         
        delayMs(1000); 
        
        // Desabilitar saída (apaga o LED)     
        GPIOB_PSOR = (1 << 19); 
        
        // Função de espera
        delayMs(1000); 
    }
    
    return 0;
}

// Função Delay
void delayMs(int n) { 
    volatile int i;    
    volatile int j;    
    for (i = 0; i < n; i++) { 
        for (j = 0; j < 7000; j++) { 
            // Loop vazio
        }    
    }
}