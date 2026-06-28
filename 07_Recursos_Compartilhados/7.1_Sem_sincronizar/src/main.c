#include <zephyr/kernel.h>
#include <zephyr/device.h>

volatile int saldo_vitrine = 0;     // Vitrine = Recurso compartilhado

// THREAD 1: Padeiro
void thread_padeiro(void *arg1, void *arg2, void *arg3){
    while (1) {
        k_sleep(K_MSEC(1000));      // Executa a cada 1s
        saldo_vitrine++;            // Produz pao
        
        printk(">>> PADEIRO: Produziu um pao.          Saldo: %d\n", saldo_vitrine);
    }
}

// THREAD 2: Cliente
void thread_cliente(void *arg1, void *arg2, void *arg3){
    while (1) {
        k_sleep(K_MSEC(1500));      // Executa a cada 1.5s
        saldo_vitrine--;            // Compra pao
        
        printk(">>> CLIENTE: Retirou um pao.           Saldo: %d\n", saldo_vitrine);
    }
}

// Definicao das threads:
#define STACK_SIZE 1024
#define THREAD_PRIORITY 5 
K_THREAD_DEFINE(padeiro_tid, STACK_SIZE, thread_padeiro, NULL, NULL, NULL, THREAD_PRIORITY, 0, 0);
K_THREAD_DEFINE(cliente_tid, STACK_SIZE, thread_cliente, NULL, NULL, NULL, THREAD_PRIORITY, 0, 0);

void main(void){
    printk("======================================");
    printk("  Simulacao Padaria - Caso 1 (Simples)  ");
    printk("======================================");

    while (1) {
        k_sleep(K_FOREVER);
    }
}