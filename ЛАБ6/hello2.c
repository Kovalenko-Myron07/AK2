// SPDX-License-Identifier: GPL-2.0
/*
 * hello2: calls print_hello() from hello1 hello_count times.
 * Lab 6: an invalid parameter value triggers BUG_ON().
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/bug.h>
#include "hello1.h"

MODULE_AUTHOR("Kovalenko Myron");
MODULE_DESCRIPTION("Hello World kernel module: caller");
MODULE_LICENSE("GPL");

static unsigned int hello_count = 1;
module_param(hello_count, uint, 0644);
MODULE_PARM_DESC(hello_count, "Number of Hello World messages (uint)");

static int __init hello2_init(void)
{
	unsigned int i;

	BUG_ON(hello_count > 10);

	if (hello_count == 0 || (hello_count >= 5 && hello_count <= 10))
		pr_warn("hello2: unusual count %u\n", hello_count);

	for (i = 0; i < hello_count; i++)
		print_hello();

	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: Goodbye, world!\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
