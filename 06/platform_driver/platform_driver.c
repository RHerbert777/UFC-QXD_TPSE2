#include <linux/init.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("UFC Quixada");

static int tpse2_probe(struct platform_device *pdev)
{
    const char *msg;
    struct device *dev = &pdev->dev;

    pr_info("TPSE2 Platform: Funcao Probe disparada pelo Kernel!\n");

    /* Leitura de propriedade declarada no no do Device Tree */
    if (of_property_read_string(dev->of_node,"debug-message",&msg) == 0) {
        pr_info("TPSE2 DTS Mensagem lida: %s\n", msg);
    }

    return 0;
}

static int tpse2_remove(struct platform_device *pdev)
{
    pr_info("TPSE2 Platform: Dispositivo desvinculado (Remove)!\n");
    return 0;
}

/* Tabela de correspondencia com a propriedade compatible do DTS */
static const struct of_device_id tpse2_dt_ids[] = {
    { .compatible = "ufc,tpse2-led-device" },
    { /* sentinela */ }
};

MODULE_DEVICE_TABLE(of, tpse2_dt_ids);

static struct platform_driver tpse2_driver = {
    .probe = tpse2_probe,
    .remove = tpse2_remove,
    .driver = {
        .name = "tpse2_platform_driver",
        .of_match_table = tpse2_dt_ids,
    },
};

module_platform_driver(tpse2_driver);