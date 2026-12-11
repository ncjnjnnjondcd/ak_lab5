// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include "hello1.h"

MODULE_AUTHOR("Maksym Martyniuk");
MODULE_DESCRIPTION("Hello1 module: list management and timing");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_event {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(event_list);

int print_hello(void)
{
	struct hello_event *event;

	event = kmalloc(sizeof(*event), GFP_KERNEL);
	if (!event) {
		pr_err("hello1: Failed to allocate memory for event\n");
		return -ENOMEM;
	}

	event->time_before = ktime_get();
	pr_info("Hello, world!\n");
	event->time_after = ktime_get();

	list_add_tail(&event->list, &event_list);
	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: Module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *event, *tmp;
	s64 duration_ns;

	list_for_each_entry_safe(event, tmp, &event_list, list) {
		duration_ns = ktime_to_ns(ktime_sub(event->time_after,
						    event->time_before));
		pr_info("hello1: Print duration: %lld ns\n", duration_ns);
		list_del(&event->list);
		kfree(event);
	}

	pr_info("hello1: Module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
