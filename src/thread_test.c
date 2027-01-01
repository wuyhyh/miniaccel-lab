/******************************************************************************
 *
 * Name: thread_test.c - Description
 * Created on 2026/12/31
 * Copyright (C) 2022 - 2026, wyh.
 *
 *****************************************************************************/

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void *worker(void *arg)
{
	sleep(1);
	printf("B\n");
	return NULL;
}

int main(void)
{
	pthread_t thread;

	printf("A\n");

	int ret = pthread_create(&thread, NULL, worker, NULL);
	if (ret != 0) {
		return 1;
	}

	// sleep(1);
	printf("C\n");

	// pthread_join(thread, NULL);

	printf("D\n");

	return 0;
}
