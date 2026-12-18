#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("UFC Quixada");

static char *dispositivo = "BeagleBone Black";
static int repeticoes = 1;

module_param(dispositivo, charp, 0644);
MODULE_PARM_DESC(dispositivo, "Nome identificador do dispositivo alvo");

module_param(repeticoes, int, 0644);
MODULE_PARM_DESC(repeticoes, "Quantidade de disparos de inicializacao");

static int __init param_init(void)
{
    int i;

    for (i = 0; i < repeticoes; i++) {
        pr_info("TPSE2: [%d] Inicializando hardware para %s\n",
                i + 1, dispositivo);
    }

    return 0;
}

static void __exit param_exit(void)
{
    pr_info("TPSE2: Descarregando driver de %s\n", dispositivo);
}

module_init(param_init);
module_exit(param_exit);