#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x7c1dcb20, "i2c_register_driver" },
	{ 0xf615a417, "i2c_smbus_read_i2c_block_data" },
	{ 0x92997ed8, "_printk" },
	{ 0xe783e261, "sysfs_emit" },
	{ 0x36a78de3, "devm_kmalloc" },
	{ 0x991b5c57, "i2c_smbus_read_byte_data" },
	{ 0xe7a831ea, "i2c_smbus_write_byte_data" },
	{ 0xc3055d20, "usleep_range_state" },
	{ 0xd8ff692a, "i2c_del_driver" },
	{ 0x474e54d2, "module_layout" },
};

MODULE_INFO(depends, "");

MODULE_ALIAS("i2c:my-bmp280");
MODULE_ALIAS("of:N*T*Ccustom,my-bmp280");
MODULE_ALIAS("of:N*T*Ccustom,my-bmp280C*");

MODULE_INFO(srcversion, "E0F046EA9BAB5397FAC03CC");
