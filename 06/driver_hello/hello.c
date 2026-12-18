#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Engenharia de Computação");
MODULE_DESCRIPTION("Modulo Basico LKMs");
MODULE_VERSION("1.0");

static int __init hello_init(void)
{
    pr_info("UFC-TPSE2: Modulo carregado!\n");
    return 0;
}

static void __exit hello_exit(void)
{
    pr_info("UFC-TPSE2: Modulo descarregado com sucesso!\n");
}

module_init(hello_init);
module_exit(hello_exit);