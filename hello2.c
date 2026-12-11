// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_AUTHOR("Maksym Martyniuk");
MODULE_DESCRIPTION("Hello2 module: parameter handling and calling print_hello");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to call print_hello()");

static int __init hello2_init(void)
{
	unsigned int i;
	int ret;

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello2: Warning: count is %u (0 or between 5 and 10)\n",
			count);

	if (count > 10) {
		pr_err("hello2: Error: count (%u) is greater than 10. Aborting.\n",
		       count);
		return -EINVAL;
	}

	for (i = 0; i < count; i++) {
		ret = print_hello();
		if (ret)
			return ret;
	}

	pr_info("hello2: Module loaded successfully\n");
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: Module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
