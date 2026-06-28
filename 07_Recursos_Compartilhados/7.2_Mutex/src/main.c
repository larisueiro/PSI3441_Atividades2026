#include <zephyr/kernel.h>
#include <zephyr/device.h>

// Definicao do recurso compartilhado e mutex
volatile int saldo_vitrine = 0; 
K_MUTEX_DEFINE(mutex);

// THREAD 1: Padeiro
void thread_padeiro(void *arg1, void *arg2, void *arg3){
    int saldo_local;
    while (1) {
        k_sleep(K_MSEC(1000));
        
        // Secao critica:
        k_mutex_lock(&mutex, K_FOREVER);        // Solicita a chave do mutex. Se outra thread estiver usando, espera
        saldo_vitrine++;                        // Operacao
        saldo_local = saldo_vitrine;            // Copia para o log fora da seçcao critica
        k_mutex_unlock(&mutex);
        
        printk(">>> PADEIRO: Produziu um pao.          Saldo: %d\n", saldo_vitrine);
    }
}

// THREAD 2: Cliente
void thread_cliente(void *arg1, void *arg2, void *arg3){
    int saldo_local;
    while (1) {
        k_sleep(K_MSEC(1500));

        // Secao critica:
        k_mutex_lock(&mutex, K_FOREVER);
        saldo_vitrine--; 
        saldo_local = saldo_vitrine;        
        k_mutex_unlock(&mutex);
        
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
    printk("  Simulacao Padaria - Caso 2 (Mutex)  ");
    printk("======================================");

    while (1) {
        k_sleep(K_FOREVER);
    }
}