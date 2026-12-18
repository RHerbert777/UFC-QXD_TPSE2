#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/gpio.h>
#include <linux/interrupt.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Engenharia de Computação");
MODULE_DESCRIPTION("Modulo interupção externa botão");
MODULE_VERSION("1.0");

//! P9_12
#define BOTAO_GPIO 572

unsigned int numero_irq;

static irqreturn_t Button_on(int irq, void *dev_id) {
    
    pr_info("UFC-TPSE2: Botão Pressionado! Interrupção capturada.\n");
    
    //interupção tratada
    return IRQ_HANDLED;
}

static int __init pratica1_init(void) {
    int ret;
    pr_info("UFC-TPSE2: Iniciando módulo de interrupção GPIO...\n");

    ret = gpio_request(BOTAO_GPIO, "Botao_Pratica1");
    if (ret < 0) {
        pr_err("UFC-TPSE2: ERRO! O GPIO %d esta ocupado (Erro %d).\n", BOTAO_GPIO, ret);
        return ret; // Aborta a inicialização se falhar
    }

    gpio_direction_input(BOTAO_GPIO);

    numero_irq = gpio_to_irq(BOTAO_GPIO);
    if (numero_irq < 0) {
        pr_err("UFC-TPSE2: ERRO ao gerar IRQ (Erro %d).\n", numero_irq);
        gpio_free(BOTAO_GPIO); // Arruma a casa antes de abortar
        return numero_irq;
    }
    pr_info("UFC-TPSE2: O GPIO %d foi mapeado para o IRQ %d\n", BOTAO_GPIO, numero_irq);


    ret = request_irq(numero_irq, Button_on, IRQF_TRIGGER_RISING, "meu_botao_irq", NULL);
    if (ret < 0) {
        pr_err("UFC-TPSE2: ERRO ao solicitar a interrupção %d (Erro %d).\n", numero_irq, ret);
        gpio_free(BOTAO_GPIO); // Arruma a casa antes de abortar
        return ret;
    }

    return 0; // Tudo correu na perfeição!
}

static void __exit pratica1_exit(void) {
    // Liberta a interrupção e o pino para que outros possam usar
    free_irq(numero_irq, NULL);
    gpio_free(BOTAO_GPIO);
    
    pr_info("UFC-TPSE2: Módulo de interrupção descarregado com sucesso!\n");
}

module_init(pratica1_init);
module_exit(pratica1_exit);