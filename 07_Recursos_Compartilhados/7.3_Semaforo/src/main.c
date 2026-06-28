#include <zephyr/kernel.h>
#include <zephyr/device.h>

#define MAXIMO 10

// Definicao do recurso compartilhado, mutex e semaforos
volatile int saldo_vitrine = 0; 
K_MUTEX_DEFINE(mutex);
K_SEM_DEFINE(paes, 0, MAXIMO);         // Começa c/ 0 paes, max 10
K_SEM_DEFINE(vagas, MAXIMO, MAXIMO);   // Começa c/ 10 vagas livres, max 10

// THREAD 1: Padeiro
void thread_padeiro(void *arg1, void *arg2, void *arg3){
    int saldo_local;
    while (1) {
        k_sleep(K_MSEC(1000));

        // Espera ter vaga na vitrine. Se "vagas" for 0 (vitrine cheia), o padeiro dorme aqui
        k_sem_take(&vagas, K_FOREVER);

        // Mutex p/ garantir acesso unico ao saldo
        k_mutex_lock(&mutex, K_FOREVER);
        saldo_vitrine++; 
        saldo_local = saldo_vitrine;
        k_mutex_unlock(&mutex);
        
        // Indica que um novo pao foi colocado na vitrine
        k_sem_give(&paes);
        printk(">>> PADEIRO: Produziu um pao.          Saldo: %d\n", saldo_vitrine);
    }
}

// THREAD 2: Cliente
void thread_cliente(void *arg1, void *arg2, void *arg3){
    int saldo_local;
    while (1) {
        k_sleep(K_MSEC(1500));

        // Espera ter pao disponivel. Se "paes" for 0 (vitrine vazia), o cliente dorme aqui
        k_sem_take(&paes, K_FOREVER);

        // Mutex p/ garantir acesso unico ao saldo
        k_mutex_lock(&mutex, K_FOREVER);
        saldo_vitrine--; 
        saldo_local = saldo_vitrine;
        k_mutex_unlock(&mutex);
        
        // Indica que uma vaga foi liberada na vitrine
        k_sem_give(&vagas);
        
        printk(">>> CLIENTE: Retirou um pao.           Saldo: %d\n", saldo_vitrine);
    }
}

// Definicao das threads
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