// SPDX-License-Identifier: GPL-2.0
/*
 * hello1: keeps the list of timestamps and exports print_hello().
 * Lab 6: on the FAIL_ON_CALL-th call kmalloc() is treated as failed.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Kovalenko Myron");
MODULE_DESCRIPTION("Hello World kernel module: list and print");
MODULE_LICENSE("GPL");

#define FAIL_ON_CALL 5

struct hello_event {
	struct list_head list;
	ktime_t time_stamp;
	ktime_t duration;
};

static LIST_HEAD(hello_list);
static unsigned int call_count;

void print_hello(void)
{
	struct hello_event *ev;
	ktime_t start, end;

	call_count++;
	if (call_count == FAIL_ON_CALL)
		ev = NULL; /* pretend that kmalloc() returned 0 */
	else
		ev = kmalloc(sizeof(*ev), GFP_KERNEL);

	start = ktime_get();
	pr_info("Hello, world!\n");
	end = ktime_get();

	ev->time_stamp = start;
	ev->duration = ktime_sub(end, start);
	list_add_tail(&ev->list, &hello_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *ev, *tmp;

	list_for_each_entry_safe(ev, tmp, &hello_list, list) {
		pr_info("hello1: print took %lld ns\n",
			ktime_to_ns(ev->duration));
		list_del(&ev->list);
		kfree(ev);
	}
	pr_info("hello1: unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
